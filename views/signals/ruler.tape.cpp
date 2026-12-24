// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.cycle.hpp"
#include "signals.internal.hpp"

namespace {
using namespace SOUND;

auto placed(Whole frames) -> Float {
  return VIEWS::AXIS::placed(VIEWS::SIGNALS::axis(), frames);
}

auto pulsed(Float place) -> Whole {
  return VIEWS::pulsed(VIEWS::AXIS::reached(VIEWS::SIGNALS::axis(), place));
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::tape() -> VIEWS::CHANGES::Tape {
  return {strip(), 0.0f, ::placed, ::pulsed, true};
}
