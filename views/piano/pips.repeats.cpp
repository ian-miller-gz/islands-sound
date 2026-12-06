// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

struct Loop {
  Whole opens = 0, held = 0, carried = 0, track = NONE;
};

auto inside(const ROLL::Box &box, GUI::NGA::Pan pan, GUI::Extent seen) -> Flag {
  return box.at.x < pan.x + seen.w && box.at.x + box.size.w > pan.x &&
         box.at.y < pan.y + seen.h && box.at.y + box.size.h > pan.y;
}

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

void landed(
  const VIEWS::LANE::Clip &span, Whole track, Vector<ROLL::Pip> &found) {
  const Inventory &pool = INVENTORY::held();
  if (span.stock >= pool.stocks.size()) return;
  const Stock &stock = pool.stocks[span.stock];
  const ::Loop loop = {
    ROLL::opened(span.at), ROLL::opened(span.frames), INVENTORY::length(stock),
    track};
  if (loop.carried == 0) return;
  for (Whole index = 0; index < stock.score.notes.size(); ++index)
    ::landed(stock.score.notes[index], index, span, loop, found);
}

}  // namespace

auto SOUND::VIEWS::ROLL::inside(const Vector<Pip> &pips) -> Vector<Pip> {
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(document(), board().c_str());
  const GUI::Extent seen = window();
  Vector<Pip> shown;
  for (const Pip &pip : pips)
    if (::inside(boxed(pip), pan, seen)) shown.push_back(pip);
  return shown;
}

auto SOUND::VIEWS::ROLL::repeats() -> Vector<Pip> {
  const LANE::Mark mark = LANE::edited(KIND::NOTES);
  if (mark.lane == NONE) return {};
  Vector<Pip> found;
  for (const LANE::Clip &span : TIMELINE::spans(mark.track, mark.lane))
    ::landed(span, mark.track, found);
  return inside(found);
}
