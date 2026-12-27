// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <island/audio.hpp>

#include "../control.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "views.settings.hpp"
#include "views.told.hpp"

namespace {
using namespace SOUND;
using ::AUDIO::System;

constexpr STRING::Hot KEY = "system", BUTTON = "settings.system.{}";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";
constexpr STRING::Hot REFUSED = "told.system.refused";
constexpr STRING::Hot SILENT = "told.system.silent";
constexpr Whole BUTTONS = 5;

Vector<System> offered;
String chosen;

auto button(Whole at) -> String { return std::format(::BUTTON, at); }

void asked() {
  ::offered = ::AUDIO::GET::systems();
  ::offered.insert(::offered.begin(), System{::AUDIO::AUTOMATIC, {}});
  if (::offered.size() > ::BUTTONS) ::offered.resize(::BUTTONS);
}

void dressed(GUI::Handle page) {
  for (Whole at = 0; at < ::offered.size(); ++at) {
    const Flag on = ::offered[at].name == ::chosen;
    GUI::set(page, ::button(at).c_str(), GUI::Style{on ? ::LIT : ::PLAIN});
  }
}

void refused(const String &name) {
  const String asked = ::AUDIO::GET::label(name);
  const String now = VIEWS::AUDIO::SYSTEM::named();
  VIEWS::TOLD::say(
    now.empty() ? TEXT::fill(::SILENT, asked)
                : TEXT::fill(::REFUSED, asked, now));
}

auto taken(const String &name) -> Flag {
  const Flag refused = RENDER::VOICE::system(name) != 0;
  CONTROL::relisten();
  if (refused) return ::refused(name), false;
  return ::chosen = name, true;
}

}  // namespace

auto SOUND::VIEWS::AUDIO::SYSTEM::named() -> String {
  return ::AUDIO::GET::label(::AUDIO::GET::report().driver);
}

void SOUND::VIEWS::AUDIO::SYSTEM::settled() {
  const String kept = KEPT::get(::KEY);
  if (kept != ::chosen) ::taken(kept);
}

void SOUND::VIEWS::AUDIO::SYSTEM::stood(GUI::Handle page) {
  ::asked();
  for (Whole at = 0; at < ::BUTTONS; ++at) {
    const Flag on = at < ::offered.size();
    GUI::set(page, ::button(at).c_str(), GUI::Visibility{on});
    if (on && at != 0)
      GUI::set(page, ::button(at).c_str(), GUI::Text{::offered[at].label});
  }
  ::dressed(page);
}

void SOUND::VIEWS::AUDIO::SYSTEM::turned(GUI::Handle page) {
  for (Whole at = 0; at < ::offered.size(); ++at) {
    if (!GUI::GET::clicked(page, ::button(at).c_str())) continue;
    if (::taken(::offered[at].name)) KEPT::put(::KEY, ::chosen);
    ::dressed(page);
    GUI::edit(page, ::button(at).c_str());
  }
}
