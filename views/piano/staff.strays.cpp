// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.heads.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

constexpr Integer FREE[] = {4, 6, 8, 10, -4, 12};
constexpr Integer HIGH = FREE[0], LOW = FREE[1];

constexpr Whole LOWER[] = {61, 64, 66, 68, 77, 79};
constexpr Whole DEEPEST = 35;

auto wanted(Whole note) -> Integer {
  const Flag low =
    note < ::DEEPEST || std::ranges::find(::LOWER, note) != std::end(::LOWER);
  return low ? ::LOW : ::HIGH;
}

auto seated(Whole note, const Vector<Integer> &taken) -> Integer {
  const auto open = [&](Integer place) {
    return std::ranges::find(taken, place) == taken.end();
  };
  const Integer place = ::wanted(note);
  if (open(place)) return place;
  const auto next = std::ranges::find_if(::FREE, open);
  return next == std::end(::FREE) ? place : *next;
}

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::strayed(Vector<Line> lines) -> Vector<Line> {
  Vector<Integer> taken;
  for (Line &line : lines) {
    if (ROLL::GET::drum(line.note) != nullptr) continue;
    line.place = ::seated(line.note, taken);
    taken.push_back(line.place);
  }
  std::ranges::stable_sort(lines, {}, &Line::place);
  return lines;
}
