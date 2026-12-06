// SPDX-License-Identifier: AGPL-3.0-or-later
#include "rig.hpp"

namespace {

constexpr STRING::Hot KNOB = "knob";
constexpr Whole PAIR = 1;
constexpr STRING::Hot ON = "● ";
constexpr STRING::Hot OFF = "○ ";

}  // namespace

auto SOUND::VIEWS::RIG::thrown(
  const AUDIO::PLUGIN::Control &published, Float value) -> STRING::Hot {
  if (published.steps != ::PAIR || listed(published)) return nullptr;
  return stepped(published, value) == 0 ? SWITCHED : LIT;
}

void SOUND::VIEWS::RIG::thrown(
  GUI::Handle page, const String &dial, const AUDIO::PLUGIN::Control &published,
  Float value) {
  const STRING::Hot worn = thrown(published, value);
  GUI::set(page, dial.c_str(), GUI::Style{worn == nullptr ? ::KNOB : worn});
}

auto SOUND::VIEWS::RIG::lamped(
  const AUDIO::PLUGIN::Control &published, Float value, const String &said)
  -> String {
  const STRING::Hot worn = thrown(published, value);
  if (worn == nullptr) return said;
  return String(worn == LIT ? ::ON : ::OFF) + said;
}
