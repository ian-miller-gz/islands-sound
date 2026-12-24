// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "commands.change.hpp"
#include "commands.history.walk.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MAPS[] = {
  HISTORY::WORD::TEMPO, HISTORY::WORD::METRE, HISTORY::WORD::SCALE,
  HISTORY::WORD::TAG};
constexpr STRING::Hot CALLS[] = {
  HISTORY::WORD::NAME, HISTORY::WORD::CHANNEL, HISTORY::WORD::DIAL};

template <Whole Size>
auto among(const STRING::Hot (&facts)[Size], const Change &change) -> Flag {
  return std::ranges::any_of(
    facts, [&](STRING::Hot fact) { return change.word == fact; });
}

template <Whole Size>
void stated(const Edit &edit, const STRING::Hot (&facts)[Size]) {
  if (edit.verb != Edit::ADDED) return;
  for (const Change &change : edit.changes)
    if (::among(facts, change)) COMMANDS::state(change, change.now);
}

}  // namespace

auto SOUND::COMMANDS::WALK::carries(const Edit &edit, const Change &change)
  -> Flag {
  return edit.verb == Edit::ADDED &&
         (::among(::MAPS, change) || ::among(::CALLS, change));
}

void SOUND::COMMANDS::WALK::restored(const Edit &edit) {
  for (const Change &change : edit.changes | std::views::reverse)
    if (carries(edit, change)) COMMANDS::state(change, change.stood);
}

void SOUND::COMMANDS::WALK::mapped(const Edit &edit) { ::stated(edit, ::MAPS); }

void SOUND::COMMANDS::WALK::called(const Edit &edit) {
  ::stated(edit, ::CALLS);
}
