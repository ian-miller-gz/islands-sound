// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../piano.internal.hpp"
#include "../piano.pips.hpp"
#include "../piano.rows.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float RULED = 40.0f;
constexpr Float AIR = 2.0f * ROLL::SPACE;
constexpr Whole LEAST = 2;
constexpr Float SLACK = 1.001f;
constexpr Float ORIGIN = 0.0f;

auto deep(const SYSTEMS::Page &page) -> Float {
  return ::RULED / page.zoom + page.deep + ::AIR;
}

auto measured(const SYSTEMS::Page &page) -> Flag {
  return !page.bars.empty() &&
         std::ranges::all_of(
           page.bars, [](const SYSTEMS::Bar &one) { return one.length > 0; });
}

auto fits(const SYSTEMS::Page &page) -> Flag {
  if (!page.staffed || !page.pitched || page.zoom <= ::ORIGIN) return false;
  if (!::measured(page)) return false;
  return page.zoom <= SYSTEMS::fit(page.tall) * ::SLACK;
}

auto bar(const SYSTEMS::Page &page, Whole at) -> Whole {
  Whole length = page.bars.front().length;
  for (const SYSTEMS::Bar &one : page.bars)
    if (one.at <= at) length = one.length;
  return length;
}

auto filled(const SYSTEMS::Page &page, Whole first) -> Whole {
  Whole last = first + ::bar(page, first);
  for (Whole next = last + ::bar(page, last);
       next < ROLL::REACH && ROLL::across(next - first) <= page.wide;
       next += ::bar(page, next))
    last = next;
  return last;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SYSTEMS::fit(Float tall) -> Float {
  const Float least = Float(::LEAST);
  return (tall - least * ::RULED) / (least * (ROWS::deep() + ::AIR));
}

auto SOUND::VIEWS::ROLL::SYSTEMS::broken(const Page &page) -> Vector<System> {
  if (!::fits(page)) return {{0, NONE, ::ORIGIN, page.deep, across(REACH)}};
  const Float deep = ::deep(page);
  Vector<System> table;
  Float top = ::ORIGIN;
  for (Whole first = 0; first < REACH;) {
    const Whole last = std::min(::filled(page, first), REACH);
    table.push_back({first, last, top, deep, page.wide});
    top += deep;
    if (first > page.reach) break;
    first = last;
  }
  return table;
}
