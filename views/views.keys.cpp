// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/input.hpp>

#include "../graph.hpp"
#include "views.hpp"
#include "views.raised.hpp"

namespace {
using namespace SOUND;

constexpr Whole BLANK = ' ';

INPUT::KEYS::Event held;
Flag drained = false;
Flag spent = false;
Flag deaf = false;
Flag hot = false;
Flag barred = false;

auto real(const VIEWS::Chord &chord) -> Flag {
  if (chord.action != INPUT::KEYS::HOTKEY || chord.control || chord.shift)
    return false;
  const Flag keyed = ::held.action == INPUT::KEYS::HOTKEY;
  if (::hot || (keyed && ::held.codepoint == chord.code)) return false;
  return INPUT::GET::pressed(INPUT::KEYS::FUNCTION + chord.code);
}

auto noted(const INPUT::KEYS::Event &key) -> Flag {
  if (key.action != INPUT::KEYS::TEXT || key.control || key.alt) return false;
  if (key.codepoint <= ::BLANK || VIEWS::spelling()) return false;
  return GRAPH::listening();
}

}  // namespace

auto SOUND::VIEWS::chorded(const Chord &chord) -> Flag {
  if (::deaf || ::barred || WINDOWS::hushed() || ::noted(::held)) return false;
  if (RAISED::up() && !RAISED::owned(chord)) return false;
  if (::real(chord)) {
    ::hot = true;
    return true;
  }
  if (::drained || !VIEWS::matched(chord, ::held)) return false;
  ::drained = true;
  ::spent = true;
  return true;
}

void SOUND::VIEWS::polled() {
  GUI::poll();
  ::held = WINDOWS::unclaimed();
  ::drained = false;
  ::spent = false;
  ::deaf = false;
  ::hot = false;
  latched(::held);
  const WINDOWS::Stand stand(WINDOWS::fronted());
  ::barred = RAISED::listed();
}

auto SOUND::VIEWS::struck() -> INPUT::KEYS::Event {
  if (::deaf || ::barred || WINDOWS::hushed() || ::noted(::held)) return {};
  if (RAISED::up() && !RAISED::owned(::held)) return {};
  if (std::exchange(::drained, true)) return {};
  return ::held;
}

void SOUND::VIEWS::listen(Flag on) { ::deaf = !on; }

auto SOUND::VIEWS::listening() -> Flag { return !::deaf; }

auto SOUND::VIEWS::escaped() -> Flag {
  if (::deaf || ::held.action != INPUT::KEYS::TEXT) return false;
  if (::held.codepoint != INPUT::KEYS::ESCAPE || WINDOWS::hushed())
    return false;
  if (lasted()) return false;
  return !std::exchange(::spent, true);
}
