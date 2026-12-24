// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.ends.hpp"
#include "piano.pips.hpp"
#include "piano.spans.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

struct Loop {
  Whole opens = 0, held = 0, carried = 0, track = NONE;
};

void landed(
  const Note &note, Whole index, const VIEWS::LANE::Clip &span,
  const ::Loop &loop, Vector<ROLL::Pip> &found) {
  const Whole first = TIMELINE::opened(note.at, span.from, loop.carried);
  const Whole plated = note.at >= span.from ? loop.carried : 0;
  for (Whole at = first + plated; at < loop.held; at += loop.carried)
    found.push_back(
      {span.stock, index, note.pitch, loop.opens + at, note.length,
       loop.track});
}

}  // namespace

void SOUND::VIEWS::ROLL::gathered(
  const LANE::Clip &span, Whole track, Vector<Pip> &wanted) {
  const Inventory &pool = INVENTORY::held();
  if (span.stock >= pool.stocks.size()) return;
  const Score &score = pool.stocks[span.stock].score;
  const Whole opens = opened(span.at);
  const Whole held = opened(span.frames);
  for (Whole index = 0; index < score.notes.size(); ++index) {
    const Note &note = score.notes[index];
    if (note.at < span.from || note.at - span.from >= held) continue;
    wanted.push_back(
      {span.stock, index, note.pitch, opens + note.at - span.from, note.length,
       track});
  }
}

void SOUND::VIEWS::ROLL::echoed(
  const LANE::Clip &span, Whole track, Vector<Pip> &found) {
  const Inventory &pool = INVENTORY::held();
  if (span.stock >= pool.stocks.size()) return;
  const Stock &stock = pool.stocks[span.stock];
  const ::Loop loop = {
    opened(span.at), opened(span.frames), VIEWS::ENDS::length(span.stock),
    track};
  if (loop.carried == 0) return;
  for (Whole index = 0; index < stock.score.notes.size(); ++index)
    ::landed(stock.score.notes[index], index, span, loop, found);
}
