// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../inventory.hpp"
#include "../score.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.internal.hpp"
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

auto written(const CONTROL::Take &take, Whole opens) -> Score {
  Score score;
  for (const CONTROL::Played &note : take.notes)
    SCORE::write(score, ::scored(take, note, opens));
  return score;
}

}  // namespace

void SOUND::COMMANDS::LANDED::noted(const CONTROL::Take &take) {
  const Whole track = CONTROL::driven();
  const Span span = CONTROL::spanned(take);
  if (take.notes.empty() || span.to <= span.from) return;
  const Whole lane = landing(track, KIND::NOTES);
  if (lane == NONE) return;
  const Whole stock = INVENTORY::add(
    std::format(NAMED, INVENTORY::held().stocks.size()), KIND::NOTES);
  if (stock == NONE) return;
  const Whole opens = TRANSPORT::pulsed(span.from);
  INVENTORY::score(stock, ::written(take, opens));
  INVENTORY::length(stock, TRANSPORT::pulsed(span.to) - opens);
  covered(track, lane, span.from, span.to);
  TIMELINE::place(
    INVENTORY::held(), track, lane,
    {.stock = stock,
     .at = span.from,
     .from = 0,
     .frames = span.to - span.from});
}
