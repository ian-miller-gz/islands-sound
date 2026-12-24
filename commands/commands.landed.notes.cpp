// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../commands.hpp"
#include "../inventory.hpp"
#include "../score.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

auto scored(const CONTROL::Take &take, const CONTROL::Played &note, Whole opens)
  -> Note {
  const Whole room = CONTROL::ended(take, CONTROL::passed(take, note.at));
  const Whole strikes = CONTROL::placed(take, note.at);
  const Whole lifts =
    strikes + std::min(note.length, room > note.at ? room - note.at : 0);
  const Whole at = TRANSPORT::pulsed(strikes);
  return {
    .pitch = note.pitch,
    .at = at > opens ? at - opens : 0,
    .length = TRANSPORT::pulsed(lifts) - at,
    .velocity = note.velocity};
}

auto written(const CONTROL::Take &take, Whole seat, Whole opens) -> Score {
  Score score;
  for (const CONTROL::Played &note : take.notes)
    if (note.seat == seat) SCORE::write(score, ::scored(take, note, opens));
  return score;
}

void laid(CONTROL::Take &take, Whole seat, const Span &span) {
  const CONTROL::Arm on = COMMANDS::LANDED::seated(take, seat);
  if (on.lane == NONE) return;
  const Whole stock = INVENTORY::add(
    std::format(COMMANDS::LANDED::NAMED, INVENTORY::held().stocks.size()),
    KIND::NOTES);
  if (stock == NONE) return;
  const Whole opens = TRANSPORT::pulsed(span.from);
  INVENTORY::score(stock, ::written(take, seat, opens));
  INVENTORY::length(stock, TRANSPORT::pulsed(span.to) - opens);
  COMMANDS::covered(on.track, on.lane, span.from, span.to);
  TIMELINE::place(
    INVENTORY::held(), on.track, on.lane,
    {.stock = stock,
     .at = span.from,
     .from = 0,
     .frames = span.to - span.from});
}

}  // namespace

void SOUND::COMMANDS::LANDED::noted(CONTROL::Take &take) {
  const Span span = CONTROL::spanned(take);
  if (span.to <= span.from) return;
  for (Whole seat = 0; seat < take.seats.size(); ++seat)
    if (std::ranges::contains(take.notes, seat, &CONTROL::Played::seat))
      ::laid(take, seat, span);
}
