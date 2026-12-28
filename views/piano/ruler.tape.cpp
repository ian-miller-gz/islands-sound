// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "piano.ruler.hpp"
#include "piano.spans.hpp"
#include "piano.tape.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;

constexpr Float AWAY = 64.0f;

VIEWS::Sided<RULER::Band> laying;

auto west() -> Float {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str()).x;
}

auto placed(Whole frames) -> Float {
  const Whole pulse = VIEWS::ROLL::opened(frames);
  const Float at = RULER::at(::laying(), Integer(pulse));
  const Whole row = VIEWS::ROLL::SYSTEMS::placed(pulse).system;
  return row == ::laying().system ? at : at + ::AWAY;
}

auto pulsed(Float place) -> Whole {
  const Float across = place / VIEWS::ROLL::scaled() + ::west();
  const Float down =
    VIEWS::ROLL::SYSTEMS::GET::systems()[::laying().system].north;
  return VIEWS::ROLL::SYSTEMS::timed({std::max(across, 0.0f), down});
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::tape(const Band &band) -> VIEWS::CHANGES::Tape {
  ::laying() = band;
  return {
    .strip = band.id,
    .placed = ::placed,
    .pulsed = ::pulsed,
    .still = !MODE::editing(),
    .paged = papered()};
}

auto SOUND::VIEWS::ROLL::tape() -> VIEWS::CHANGES::Tape {
  return RULER::tape(RULER::bands().front());
}
