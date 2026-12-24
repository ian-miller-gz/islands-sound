// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.sing.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;
using ARRANGEMENT::TRACK::LANE::Clip;
using SING::Seat;
using SING::Target;

constexpr STRING::Hot NAMED = "{} melody";

Seat last;

auto stocked(const String &name, const MELODY::Place &place, const Score &score)
  -> Whole {
  const Whole stock = INVENTORY::add(name, KIND::NOTES);
  if (stock == NONE) return NONE;
  INVENTORY::score(stock, score);
  INVENTORY::length(
    stock, SCORE::pulsed(place.at + place.frames, place.tempos) -
             SCORE::pulsed(place.at, place.tempos));
  return stock;
}

auto seated(const Target &target, const Seat &from, const String &track)
  -> Seat {
  if (target.kind == Target::TRACK) return SING::tracked(track);
  if (target.kind == Target::FRESH)
    return {.track = from.track, .lane = SING::laned(from.track)};
  return {.track = from.track, .lane = target.lane};
}

void placed(Seat &seat, const Clip &span) {
  if (seat.lane == NONE) return;
  seat.placement =
    TIMELINE::place(INVENTORY::held(), seat.track, seat.lane, span);
  if (seat.placement == NONE) return;
  HISTORY::record(
    {.act = SING::ACT,
     .placements = {
       {.track = seat.track,
        .lane = seat.lane,
        .placement = seat.placement,
        .span = span}}});
}

}  // namespace

auto SOUND::COMMANDS::SING::named() -> String {
  const Vector<Clip> spans = TIMELINE::spans(seat().track, seat().lane);
  if (seat().placement >= spans.size()) return {};
  return std::format(
    ::NAMED, TIMELINE::called(INVENTORY::held(), spans[seat().placement]));
}

auto SOUND::COMMANDS::SING::write(
  const Target &target, const MELODY::Fit &fit, const String &track) -> Seat {
  const MELODY::Line *line = read();
  if (line == nullptr) return {};
  const MELODY::Place place = SING::place();
  const Score score = MELODY::written(*line, place, fit);
  if (score.notes.empty()) return {};
  const Seat from = seat();
  const String name = named();
  cancel();
  const Whole stock = ::stocked(name, place, score);
  if (stock == NONE) return {};
  HISTORY::begin();
  Seat seat = ::seated(target, from, track);
  ::placed(seat, {.stock = stock, .at = place.at, .frames = place.frames});
  HISTORY::act(ACT);
  HISTORY::end();
  return ::last = seat;
}

auto SOUND::COMMANDS::SING::landed() -> Seat {
  return std::exchange(::last, Seat{});
}
