// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.cycle.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;

auto placed(Whole frames) -> Float {
  return VIEWS::AXIS::placed(VIEWS::WAVE::axis(), frames);
}

auto pulsed(Float place) -> Whole {
  return VIEWS::pulsed(VIEWS::AXIS::reached(VIEWS::WAVE::axis(), place));
}

}  // namespace

auto SOUND::VIEWS::WAVE::tape() -> VIEWS::CHANGES::Tape {
  return {strip(), 0.0f, ::placed, ::pulsed, true};
}
