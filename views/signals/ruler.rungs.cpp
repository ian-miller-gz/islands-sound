// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../views.warp.hpp"
#include "signals.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float CROWD = 44.0f;
constexpr Whole MINUTE = 60;

auto clocked(Whole pulses) -> String {
  if (VIEWS::numbered(TRANSPORT::sections(), Integer(pulses)).empty())
    return String();
  const Whole seconds = TRANSPORT::framed(pulses) / RATE;
  return std::format("{}:{:02}", seconds / ::MINUTE, seconds % ::MINUTE);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::axis(Float crowd) -> WARP::Axis {
  const Float grain = Float(GRAIN);
  const Float west = GUI::NGA::GET::pan(document(), board().c_str()).x;
  return {scaled() / grain, crowd, west * grain, window() * grain};
}

auto SOUND::VIEWS::SIGNALS::rung() -> Whole {
  return WARP::stepped(axis(::CROWD));
}

auto SOUND::VIEWS::SIGNALS::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  return WARP::ruled(::clocked, axis(::CROWD));
}
