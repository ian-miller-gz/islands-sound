// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "piano.notation.hpp"
#include "piano.notes.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

VIEWS::Sided<Vector<STAFF::Line>> kept;

struct Played {
  Whole gathered = NONE;
  Vector<Whole> pitches;
};

VIEWS::Sided<Played> played;

auto pitches() -> const Vector<Whole> & {
  auto &[gathered, found] = ::played();
  const Whole now = ROLL::GET::gathering();
  if (std::exchange(gathered, now) == now) return found;
  found.clear();
  for (const ROLL::Pip &pip : ROLL::pips()) found.push_back(pip.pitch);
  std::ranges::sort(found);
  found.erase(std::ranges::unique(found).begin(), found.end());
  return found;
}

auto composed() -> Vector<STAFF::Line> {
  if (ROLL::GET::notation() != ROLL::PERCUSSION) return {};
  const Vector<STAFF::Line> lines =
    STAFF::placed(ROLL::GET::voices(), ::pitches());
  if (ROLL::GET::presentation() != ROLL::PRESENTATION::GRID)
    return STAFF::strayed(lines);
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
VIEWS::Sided<Whole> linings, seen;

auto drums() -> Fence {
  Integer foot = STAFF::FOOT;
  for (const STAFF::Line &line : ::kept()) foot = std::max(foot, line.place);
  return {STAFF::TOP, foot};
}

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::GET::lines() -> const Vector<Line> & {
  return ::kept();
}

auto SOUND::VIEWS::ROLL::STAFF::GET::lining() -> Whole {
  Vector<Line> lines = ::composed();
  const Flag same = std::ranges::equal(lines, ::kept(), ::same);
  if (!same) ::kept() = std::move(lines);
  const ::Fence fence = ::drums();
  const Flag fenced = std::exchange(::fences(), fence) == fence;
  if (!same || !fenced) ++::linings();
  return ::linings();
}

auto SOUND::VIEWS::ROLL::STAFF::placed(Whole pitch) -> Integer {
  for (const Line &line : ::kept())
    if (line.note == pitch) return line.place;
  return NOWHERE;
}

auto SOUND::VIEWS::ROLL::STAFF::relined() -> Flag {
  const Whole now = GET::lining();
  return std::exchange(::seen(), now) != now;
}

auto SOUND::VIEWS::ROLL::STAFF::top() -> Integer { return ::fences().top; }

auto SOUND::VIEWS::ROLL::STAFF::foot() -> Integer { return ::fences().foot; }
