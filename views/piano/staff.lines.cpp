// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../transport.hpp"
#include "piano.internal.hpp"
#include "piano.notation.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

VIEWS::Sided<Vector<STAFF::Line>> kept;

auto pitches() -> Vector<Whole> {
  Vector<Whole> found;
  for (const ROLL::Pip &pip : ROLL::pips()) found.push_back(pip.pitch);
  std::ranges::sort(found);
  found.erase(std::ranges::unique(found).begin(), found.end());
  return found;
}

auto composed() -> Vector<STAFF::Line> {
  if (ROLL::GET::pitched()) return STAFF::pitched(TRANSPORT::keyed(0));
  if (ROLL::GET::notation() != ROLL::PERCUSSION) return {};
  const Vector<STAFF::Line> lines =
    STAFF::placed(ROLL::GET::voices(), ::pitches());
  if (ROLL::GET::presentation() != ROLL::PRESENTATION::GRID) return lines;
  return STAFF::gridded(lines);
}

auto same(const STAFF::Line &one, const STAFF::Line &two) -> Flag {
  return one.place == two.place && one.note == two.note && one.name == two.name;
}

struct Fence {
  Integer top = STAFF::TOP, foot = STAFF::FOOT;
  auto operator==(const Fence &) const -> Bool = default;
};

VIEWS::Sided<Fence> fences;

auto drums() -> Fence {
  Integer foot = STAFF::FOOT;
  for (const STAFF::Line &line : ::kept()) foot = std::max(foot, line.place);
  return {STAFF::TOP, foot};
}

auto grand() -> Fence {
  Integer high = STAFF::GRAND[0], low = std::rbegin(STAFF::GRAND)[0];
  for (const Whole pitch : ::pitches()) {
    const Integer place = STAFF::placed(pitch);
    if (place == STAFF::NOWHERE) continue;
    high = std::min(high, place);
    low = std::max(low, place);
  }
  return {high - (high % 2 + 2) % 2 - STAFF::HEADROOM, low + STAFF::HEADROOM};
}

constexpr auto (*FENCES[])() -> Fence = {::drums, ::grand};

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::GET::lines() -> const Vector<Line> & {
  return ::kept();
}

auto SOUND::VIEWS::ROLL::STAFF::placed(Whole pitch) -> Integer {
  for (const Line &line : ::kept())
    if (line.note == pitch) return line.place;
  return NOWHERE;
}

auto SOUND::VIEWS::ROLL::STAFF::relined() -> Flag {
  Vector<Line> lines = ::composed();
  const Flag same = std::ranges::equal(lines, ::kept(), ::same);
  if (!same) ::kept() = std::move(lines);
  const ::Fence fence = ::FENCES[ROLL::GET::pitched()]();
  return !(std::exchange(::fences(), fence) == fence) || !same;
}

auto SOUND::VIEWS::ROLL::STAFF::top() -> Integer { return ::fences().top; }

auto SOUND::VIEWS::ROLL::STAFF::foot() -> Integer { return ::fences().foot; }
