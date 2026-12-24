// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.cycle.hpp"
#include "arrangement.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

auto placed(Whole frames) -> Float {
  return VIEWS::AXIS::placed(VIEWS::ARRANGEMENT::axis(), frames);
}

auto pulsed(Float place) -> Whole {
  return VIEWS::pulsed(VIEWS::AXIS::reached(VIEWS::ARRANGEMENT::axis(), place));
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::tape() -> VIEWS::CHANGES::Tape {
  return {strip(), GUTTER, ::placed, ::pulsed, true};
}
