// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include <island/gui/tip.hpp>

#include "../../control.hpp"
#include "params.internal.hpp"
#include "params.unheard.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot HINT = "rig.arm.hint";
constexpr STRING::Hot CAUTION = "rig.warn.hint";
constexpr STRING::Hot PLAIN = "icon";
constexpr STRING::Hot STANDING = "accent";
constexpr STRING::Hot LIT = "armlit";
constexpr auto LOOKS =
  std::to_array({std::to_array({PLAIN, STANDING}), std::to_array({LIT, LIT})});

void toggle(const RACK::Row &row) {
  if (RACK::listening(row)) return CONTROL::MAP::cancel();
  CONTROL::MAP::arm(RACK::addressed(row));
}

void warn(GUI::Handle page, const String &cell, const RACK::Row &row) {
  const String id = cell + "." + VIEWS::RIG::WARNED;
  const CONTROL::MAP::Binding held = CONTROL::MAP::bound(RACK::addressed(row));
  const Flag lost = held.number != NONE && RACK::orphaned(held);
  GUI::set(page, id.c_str(), GUI::Visibility{lost});
  GUI::TIP::note(page, id.c_str(), GUI::GET::text(page, ::CAUTION));
}

}  // namespace

void SOUND::VIEWS::RACK::arm(
  GUI::Handle page, const String &cell, const Row &row) {
  const String id = cell + "." + RIG::ARMED;
  GUI::set(page, id.c_str(), GUI::Visibility{true});
  if (GUI::GET::clicked(page, id.c_str())) ::toggle(row);
  const Flag bound = CONTROL::MAP::bound(addressed(row)).number != NONE;
  GUI::set(page, id.c_str(), GUI::Style{::LOOKS[listening(row)][bound]});
  GUI::TIP::note(page, id.c_str(), GUI::GET::text(page, ::HINT));
  ::warn(page, cell, row);
}
