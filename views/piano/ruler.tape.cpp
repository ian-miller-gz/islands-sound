// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../views.internal.hpp"
#include "piano.ruler.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;

VIEWS::Sided<RULER::Band> laying;

auto west() -> Float {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str()).x;
}

auto placed(Whole frames) -> Float {
  return RULER::at(::laying(), Integer(VIEWS::ROLL::opened(frames)));
}

auto pulsed(Float place) -> Whole {
  const Float across = place / VIEWS::ROLL::scaled() + ::west();
  const Whole into = across <= 0.0f ? 0 : Whole(across * VIEWS::ROLL::grain());
  return VIEWS::ROLL::SYSTEMS::GET::systems()[::laying().system].first + into;
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::tape(const Band &band) -> VIEWS::CHANGES::Tape {
  ::laying() = band;
  return {band.id, 0.0f, ::placed, ::pulsed};
}

auto SOUND::VIEWS::ROLL::tape() -> VIEWS::CHANGES::Tape {
  return RULER::tape(RULER::bands().front());
}
