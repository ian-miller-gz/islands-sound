// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;
using ARRANGEMENT::TRACK::LANE::Clip;
using COMMANDS::RIDE::Ridden;
using COMMANDS::RIDE::Stroke;

auto lanes(Whole track) -> const Vector<Lane> & {
  return TIMELINE::held().tracks[track].lanes;
}

auto stocked(const Ridden &ridden, const Vector<Turn> &turns, Whole length)
  -> Whole {
  const Whole stock = INVENTORY::add(ridden.name, KIND::CONTROL);
  if (stock == NONE) return NONE;
  INVENTORY::content(stock, {.turns = turns});
  INVENTORY::length(stock, length);
  return stock;
}

void changed(const Ridden &ridden, Whole on, Whole row, const Stroke &stroke) {
  Clip clip = ::lanes(ridden.track)[on].clips[row];
  const Stock &held = INVENTORY::held().stocks[clip.stock];
  const Whole length =
    std::max(INVENTORY::length(held), clip.from + clip.frames);
  const Vector<Turn> turns = COMMANDS::RIDE::overlaid(
    COMMANDS::RIDE::unrolled(held, clip), ridden.address.parameter,
    COMMANDS::RIDE::within(stroke, clip));
  clip.stock = ::stocked(ridden, turns, length);
  if (clip.stock == NONE) return;
  TIMELINE::lift(ridden.track, on, row);
  TIMELINE::place(INVENTORY::held(), ridden.track, on, row, clip);
}

void added(const Ridden &ridden, Whole on, const Stroke &stroke, Span room) {
  const Clip clip = {.at = room.from, .frames = room.to - room.from};
  const Stroke part = COMMANDS::RIDE::within(stroke, clip);
  const Whole stock = ::stocked(ridden, part.points, clip.frames);
  if (stock == NONE) return;
  TIMELINE::place(
    INVENTORY::held(), ridden.track, on,
    {.stock = stock, .at = clip.at, .frames = clip.frames});
}

void stroked(const Ridden &ridden, Whole on, const Stroke &stroke) {
  Vector<Span> met;
  for (Whole row = 0; row < ::lanes(ridden.track)[on].clips.size(); ++row) {
    const Clip clip = ::lanes(ridden.track)[on].clips[row];
    const Whole closes = clip.at + clip.frames;
    if (clip.at >= stroke.to || closes <= stroke.from) continue;
    met.push_back({clip.at, closes});
    ::changed(ridden, on, row, stroke);
  }
  std::ranges::sort(met, {}, &Span::from);
  Whole reached = stroke.from;
  for (const Span &span : met) {
    if (span.from > reached) ::added(ridden, on, stroke, {reached, span.from});
    reached = std::max(reached, span.to);
  }
  if (reached < stroke.to) ::added(ridden, on, stroke, {reached, stroke.to});
}

}  // namespace

void SOUND::COMMANDS::RIDE::laid(const Ridden &ridden) {
  const Whole on = lane(ridden);
  if (on == NONE) return;
  for (const Stroke &stroke : ridden.strokes) ::stroked(ridden, on, stroke);
}
