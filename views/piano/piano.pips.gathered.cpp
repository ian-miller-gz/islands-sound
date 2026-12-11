// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "piano.pips.hpp"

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

auto SOUND::VIEWS::ROLL::pips() -> Vector<Pip> {
  const LANE::Mark mark = LANE::edited(KIND::NOTES);
  Vector<Pip> wanted;
  for (const ARRANGEMENT::TRACK::LANE::Clip &span :
       TIMELINE::spans(mark.track, mark.lane))
    gathered(span, mark.track, wanted);
  return wanted;
}
