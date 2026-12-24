// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "piano.acts.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND::VIEWS::ROLL;
namespace KEYS = INPUT::KEYS;

constexpr Whole CASED = 'a' - 'A';

SOUND::VIEWS::WINDOWS::Each<Flag> typing;

auto folded(Whole code) -> Whole {
  return code >= 'a' && code <= 'z' ? code - ::CASED : code;
}

auto matched(const Act &act, const KEYS::Event &key) -> Flag {
  if (act.action != key.action) return false;
  if (act.control != key.control || act.shift != key.shift) return false;
  if (act.action != KEYS::TEXT) return true;
  return act.letter == ::folded(key.codepoint);
}

auto typed(GUI::Handle page) -> Flag {
  return GUI::GET::seated(page) ||
         GUI::GET::seated(SOUND::VIEWS::TOOLS::page());
}

auto shut(const KEYS::Event &key, Flag open) -> Flag {
  return open && key.action == KEYS::TEXT && key.codepoint == KEYS::ESCAPE;
}

void closed(GUI::Handle page) {
  if (GUI::GET::seated(page)) GUI::edit(page, "");
}

}  // namespace

auto SOUND::VIEWS::ROLL::acted(GUI::Handle page, const INPUT::KEYS::Event &key)
  -> Flag {
  const Flag open = std::exchange(::typing(), ::typed(page));
  if (::shut(key, open)) {
    ::closed(page);
    ::closed(SOUND::VIEWS::TOOLS::page());
    return true;
  }
  for (const Act &act : acts()) {
    if (!::matched(act, key) || (MODE::editing() && !act.every)) continue;
    act.act(page);
    return true;
  }
  return false;
}
