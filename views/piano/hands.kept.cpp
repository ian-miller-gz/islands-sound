// SPDX-License-Identifier: AGPL-3.0-or-later

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.keys.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

auto plate(Whole row) -> String {
  return GUI::SAC::SEAT::named(ROLL::board().c_str(), row);
}

auto placed(const ROLL::Pip &one, const ROLL::Pip &other) -> Flag {
  return one.stock == other.stock && one.pitch == other.pitch &&
         one.at == other.at && one.track == other.track;
}

auto found(const Vector<ROLL::Pip> &wanted, const ROLL::Pip &pip) -> Whole {
  Whole reshaped = NONE;
  for (Whole row = 0; row < wanted.size(); ++row) {
    if (!::placed(wanted[row], pip)) continue;
    if (wanted[row].length == pip.length) return row;
    if (wanted[row].index == pip.index) reshaped = row;
  }
  return reshaped;
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::kept(
  GUI::Handle page, const Vector<Pip> &was, const Vector<Pip> &wanted)
  -> Vector<Flag> {
  if (was == wanted) return {};
  Vector<Flag> marks(wanted.size(), false);
  Flag chosen = false;
  for (Whole row = 0; row < was.size(); ++row) {
    if (!GUI::NGA::GET::selected(page, ::plate(row).c_str())) continue;
    chosen = true;
    const Whole stands = ::found(wanted, was[row]);
    if (stands != NONE) marks[stands] = true;
  }
  if (!chosen) return {};
  for (Whole row = wanted.size(); row < was.size(); ++row)
    GUI::NGA::set(page, ::plate(row).c_str(), GUI::NGA::Selected{false});
  return marks;
}

void SOUND::VIEWS::ROLL::HANDS::restated(
  GUI::Handle page, const Vector<Flag> &marks) {
  for (Whole row = 0; row < marks.size(); ++row)
    GUI::NGA::set(
      page, ::plate(row).c_str(), GUI::NGA::Selected{Flag(marks[row])});
}

auto SOUND::VIEWS::ROLL::HANDS::semitoned(const Pip &pip, const Step &step)
  -> Whole {
  const Integer way = step.rows < 0 ? -1 : 1;
  Integer wanted = Integer(pip.pitch) + step.rows;
  while (wanted >= 0 && wanted <= Integer(HIGHEST)) {
    if (degreed(Whole(wanted), pip.at) == Whole(wanted)) return Whole(wanted);
    wanted += way;
  }
  return NONE;
}
