// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "../views.warp.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr Float CROWD = 44.0f;

auto barred(Whole pulses) -> String {
  return VIEWS::numbered(TRANSPORT::sections(), Integer(pulses));
}

auto axis() -> VIEWS::WARP::Axis {
  const Float west =
    GUI::NGA::GET::pan(VIEWS::document(), WAVE::board().c_str()).x;
  return {WAVE::scaled(), ::CROWD, west, WAVE::window()};
}

}  // namespace

auto SOUND::VIEWS::WAVE::rung() -> Whole { return WARP::stepped(::axis()); }

auto SOUND::VIEWS::WAVE::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  return WARP::ruled(::barred, ::axis());
}
