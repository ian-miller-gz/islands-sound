// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../score.hpp"
#include "../../transport.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr Float CROWD = 44.0f;

auto barred(Whole pulses) -> String {
  return VIEWS::numbered(TRANSPORT::sections(), Integer(pulses));
}

auto warped() -> VIEWS::WARP::Axis {
  return VIEWS::AXIS::warped(WAVE::axis(), ::CROWD);
}

}  // namespace

auto SOUND::VIEWS::WAVE::rung() -> Whole { return WARP::stepped(::warped()); }

auto SOUND::VIEWS::WAVE::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  return WARP::ruled(::barred, ::warped());
}
