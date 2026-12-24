// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

auto inside(const ROLL::Box &box, GUI::NGA::Pan pan, GUI::Extent seen) -> Flag {
  return box.at.x < pan.x + seen.w && box.at.x + box.size.w > pan.x &&
         box.at.y < pan.y + seen.h && box.at.y + box.size.h > pan.y;
}

}  // namespace

auto SOUND::VIEWS::ROLL::inside(const Vector<Pip> &pips) -> Vector<Pip> {
  Vector<Pip> shown;
  if (pips.empty()) return shown;
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(document(), board().c_str());
  const GUI::Extent seen = window();
  for (const Pip &pip : pips)
    if (::inside(boxed(pip), pan, seen)) shown.push_back(pip);
  return shown;
}

auto SOUND::VIEWS::ROLL::repeats() -> Vector<Pip> { return inside(repeated()); }
