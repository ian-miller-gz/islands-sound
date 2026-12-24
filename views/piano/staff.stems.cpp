// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>
#include <utility>

#include "piano.heads.hpp"
#include "piano.modes.hpp"
#include "piano.notes.hpp"
#include "piano.staff.hpp"
#include "piano.stems.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

struct Hit {
  Whole at = 0;
  Integer place = 0;
  Flag foot = false;
  auto operator==(const Hit &) const -> Bool = default;
};

constexpr Float LENGTH = 3.5f, WAYS[] = {-1.0f, 1.0f};

VIEWS::Sided<Vector<Hit>> kept;
VIEWS::Sided<Whole> turn = {{NONE, NONE}};
VIEWS::Sided<Vector<STAFF::Stem>> stood;

auto before(const Hit &one, const Hit &two) -> Flag {
  return std::tie(one.foot, one.at, one.place) <
         std::tie(two.foot, two.at, two.place);
}

auto hits() -> Vector<Hit> {
  Vector<Hit> found;
  if (!ROLL::GET::staffed()) return found;
  for (const ROLL::Pip &pip : ROLL::plates()) {
    const Integer place = STAFF::placed(pip.pitch);
    const ROLL::Drum *drum = ROLL::GET::drum(pip.pitch);
    if (place == STAFF::NOWHERE) continue;
    found.push_back({pip.at, place, drum != nullptr && drum->foot});
  }
  std::ranges::sort(found, ::before);
  return found;
}

auto tipped(const Hit &hit) -> Float {
  return STAFF::centred(hit.place) + ::WAYS[hit.foot] * ::LENGTH * ROLL::SPACE;
}

auto grouped(const Vector<Hit> &hits) -> Vector<STAFF::Stem> {
  Vector<STAFF::Stem> stems;
  for (const Hit &hit : hits) {
    const Flag shared = !stems.empty() && stems.back().at == hit.at &&
                        stems.back().foot == hit.foot;
    if (!shared)
      stems.push_back({hit.at, hit.place, ::tipped(hit), hit.foot});
    else if (hit.foot)
      stems.back().tip = ::tipped(hit);
    else
      stems.back().from = hit.place;
  }
  return stems;
}

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::GET::stems() -> const Vector<Stem> & {
  return ::stood();
}

auto SOUND::VIEWS::ROLL::STAFF::centred(Integer place) -> Float {
  return (Float(place - top()) + HALF) * STEP;
}

void SOUND::VIEWS::ROLL::STAFF::stemmed() {
  const Whole now = ROLL::GET::turn();
  if (std::exchange(::turn(), now) == now) return;
  Vector<Hit> hits = ::hits();
  const Flag moved = hits != ::kept();
  if (moved) {
    ::kept() = std::move(hits);
    ::stood() = ::grouped(::kept());
  }
  upright(moved);
}

void SOUND::VIEWS::ROLL::STAFF::SHED::stemmed() {
  ::kept().clear();
  ::stood().clear();
  ::turn() = NONE;
  upright();
}
