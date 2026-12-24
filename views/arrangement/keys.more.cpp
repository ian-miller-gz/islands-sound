// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../transport.hpp"
#include "../views.ask.hpp"
#include "../views.keys.hpp"
#include "../views.split.regions.hpp"
#include "../views.warp.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"
#include "keys.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Carry;

auto stepped(Whole at, Flag bar, Flag forth) -> Whole {
  const Whole pulses = VIEWS::ARRANGEMENT::step();
  if (pulses == 0) {
    const Whole span = VIEWS::ARRANGEMENT::rung().span;
    return forth ? at + span : at >= span ? at - span : NONE;
  }
  const Whole pulse = TRANSPORT::pulsed(at);
  const Whole from = forth || pulse == 0 ? pulse : pulse - 1;
  const Span held = TRANSPORT::barred(from);
  const Whole step = bar ? held.to - held.from : pulses;
  if (step == 0 || (!forth && pulse < step)) return NONE;
  const Integer past = Integer(at) - Integer(TRANSPORT::framed(pulse));
  const Integer landed =
    Integer(TRANSPORT::framed(forth ? pulse + step : pulse - step)) + past;
  return landed < 0 ? NONE : Whole(landed);
}

auto carried(Flag bar, Flag forth) -> Vector<Carry> {
  const Vector<Box> &laid = VIEWS::ARRANGEMENT::boxes();
  Vector<Carry> moved;
  for (const Whole row : VIEWS::ARRANGEMENT::chosen()) {
    if (row >= laid.size()) return {};
    Box cut = laid[row];
    cut.at = ::stepped(cut.at, bar, forth);
    if (cut.at == NONE) return {};
    if (cut.kind == KIND::NOTES)
      cut.frames = VIEWS::WARP::carried(laid[row].at, cut.frames, cut.at);
    moved.push_back({row, cut});
  }
  std::ranges::sort(moved, [forth](const Carry &one, const Carry &two) {
    return forth ? one.cut.at > two.cut.at : one.cut.at < two.cut.at;
  });
  return moved;
}

void nudged(Flag bar, Flag forth) {
  const Vector<Carry> moved = ::carried(bar, forth);
  if (moved.empty() || VIEWS::ARRANGEMENT::crowded(moved)) return;
  VIEWS::ARRANGEMENT::spanned(moved);
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::all(GUI::Handle) {
  Vector<Whole> rows(boxes().size());
  for (Whole row = 0; row < rows.size(); ++row) rows[row] = row;
  chosen(rows);
}

void SOUND::VIEWS::ARRANGEMENT::none(GUI::Handle) {
  if (GUI::GET::seated(SPLIT::home()) || ASK::standing()) return;
  if (VIEWS::escaped()) chosen({});
}

void SOUND::VIEWS::ARRANGEMENT::later(GUI::Handle) { ::nudged(false, true); }

void SOUND::VIEWS::ARRANGEMENT::earlier(GUI::Handle) { ::nudged(false, false); }

void SOUND::VIEWS::ARRANGEMENT::after(GUI::Handle) { ::nudged(true, true); }

void SOUND::VIEWS::ARRANGEMENT::before(GUI::Handle) { ::nudged(true, false); }
