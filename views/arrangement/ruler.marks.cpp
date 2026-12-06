// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "../views.warp.hpp"
#include "arrangement.internal.hpp"

namespace {
using namespace SOUND;

auto west() -> Float {
  return GUI::NGA::GET::pan(
           VIEWS::document(), VIEWS::ARRANGEMENT::board().c_str())
    .x;
}

auto scale() -> Float {
  return GUI::NGA::GET::zoom(
           VIEWS::document(), VIEWS::ARRANGEMENT::board().c_str())
    .value;
}

auto framed(Whole pulses) -> Whole {
  return Whole(Float(pulses) * VIEWS::ARRANGEMENT::RUNGS::local());
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::beat() -> Whole {
  return ::framed(opening().beat);
}

auto SOUND::VIEWS::ARRANGEMENT::opening() -> TRANSPORT::Section {
  const Float pan = ::west() * Float(GRAIN);
  return VIEWS::standing(
    TRANSPORT::sections(), pan <= 0.0f ? 0 : TRANSPORT::pulsed(Whole(pan)));
}

auto SOUND::VIEWS::ARRANGEMENT::bar() -> Whole {
  return ::framed(opening().bar);
}

auto SOUND::VIEWS::ARRANGEMENT::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  const Float grain = Float(GRAIN);
  const Whole pulses = step();
  const Float pan = ::west() * grain, seen = window() * grain;
  if (pulses == 0) return GUI::SAC::LADDER::dress(rung(), 0, pan, seen);
  return VIEWS::WARP::dressed(
    RUNGS::ladder, {::scale() / grain, CROWD, pan, seen});
}
