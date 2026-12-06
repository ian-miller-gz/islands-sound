// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "kind.doors.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::KIND;

struct Resting {
  Whole kind;
  STRING::Hot line;
};

constexpr Resting RESTING[] = {{LOGIC, "logic rests"}};

constexpr Whole CARRIED[] = {AUDIO, NOTES, CONTROL, PROGRAM, LOGIC};

Flag lifted[std::size(RESTING)] = {};

constexpr auto stated(const Resting &row) -> Flag {
  return row.kind < std::size(NAMES) && row.line && *row.line;
}

static_assert(std::ranges::all_of(RESTING, stated));
static_assert(std::ranges::all_of(CARRIED, [](Whole kind) {
  return kind < std::size(NAMES);
}));

auto row(Whole kind) -> Whole {
  for (Whole at = 0; at < std::size(::RESTING); ++at)
    if (::RESTING[at].kind == kind) return at;
  return NONE;
}

}  // namespace

auto SOUND::KIND::GET::rest(Whole kind) -> STRING::Hot {
  const Whole at = ::row(kind);
  return at == NONE || ::lifted[at] ? "" : ::RESTING[at].line;
}

auto SOUND::KIND::GET::resting() -> Vector<Whole> {
  Vector<Whole> kinds;
  for (const ::Resting &row : ::RESTING)
    if (SOUND::KIND::resting(row.kind)) kinds.push_back(row.kind);
  return kinds;
}

auto SOUND::KIND::GET::born() -> Vector<Whole> {
  Vector<Whole> kinds;
  for (const Whole kind : ::CARRIED)
    if (!SOUND::KIND::resting(kind)) kinds.push_back(kind);
  return kinds;
}

auto SOUND::KIND::GET::awake() -> Vector<Whole> {
  Vector<Whole> kinds;
  for (Whole kind = 0; kind < std::size(NAMES); ++kind)
    if (!SOUND::KIND::resting(kind)) kinds.push_back(kind);
  return kinds;
}

auto SOUND::KIND::resting(Whole kind) -> Flag {
  return GET::rest(kind)[0] != '\0';
}

auto SOUND::KIND::wake(Whole kind) -> Flag {
  const Whole at = ::row(kind);
  if (at == NONE) return false;
  ::lifted[at] = true;
  return true;
}
