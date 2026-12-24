// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "piano.loudness.hpp"
#include "piano.modes.hpp"
#include "piano.notes.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;

struct Ground {
  Whole turn = NONE, system = NONE;
  auto operator==(const Ground &) const -> Bool = default;
};

struct Laid {
  Ground ground;
  Whole gathered = NONE;
  Vector<Whole> edited;
  GUI::Extent room;
  Flag still = false;
  auto operator==(const Laid &) const -> Bool = default;
};

VIEWS::Sided<Ground> grounds;
VIEWS::Sided<Vector<LOUDNESS::Stem>> kept;
VIEWS::Sided<Laid> laid;

auto ground() -> Ground { return {ROLL::GET::turn(), LOUDNESS::GET::system()}; }

auto fetched() -> Vector<LOUDNESS::Stem> {
  Vector<LOUDNESS::Stem> stems;
  const Vector<ROLL::Pip> &plates = ROLL::plates();
  for (Whole row = 0; row < plates.size(); ++row) {
    if (plates[row].stock == NONE || plates[row].index == NONE) continue;
    const ROLL::SYSTEMS::Place at = ROLL::SYSTEMS::placed(plates[row].at);
    if (at.system == LOUDNESS::GET::system())
      stems.push_back({row, plates[row].stock, plates[row].index, at.x});
  }
  return stems;
}

}  // namespace

auto SOUND::VIEWS::ROLL::LOUDNESS::gathered() -> const Vector<Stem> & {
  const ::Ground now = ::ground();
  if (!(std::exchange(::grounds(), now) == now)) ::kept() = ::fetched();
  return ::kept();
}

auto SOUND::VIEWS::ROLL::LOUDNESS::moved(GUI::Handle page) -> Flag {
  const ::Laid now = {
    ::ground(), ROLL::GET::gathering(), edited(page),
    GUI::GET::measured(page, STRIP), !GET::held()};
  return !(std::exchange(::laid(), now) == now) || !now.still;
}

void SOUND::VIEWS::ROLL::LOUDNESS::cleared() {
  ::laid() = {};
  ::grounds() = {};
}
