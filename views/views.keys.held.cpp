// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>
#include <utility>

#include "views.keys.hpp"

namespace {

Whole last = 0;
Flag heard = false, again = false, early = false;

}  // namespace

void SOUND::VIEWS::latched(const INPUT::KEYS::Event &key) {
  const Flag text = key.action == INPUT::KEYS::TEXT && key.codepoint != 0;
  const Whole code = text ? folded(key.codepoint) : 0;
  const Flag before = std::exchange(::early, code != 0);
  if (code != 0 && code != ::last) {
    ::last = code;
    ::again = false;
    ::heard = INPUT::GET::held(code);
    return;
  }
  const Flag held = ::last != 0 && INPUT::GET::held(::last);
  ::again = code != 0 && ::heard && held;
  ::heard = held && (::heard || before || code != 0);
}

auto SOUND::VIEWS::lasted() -> Flag { return ::again; }
