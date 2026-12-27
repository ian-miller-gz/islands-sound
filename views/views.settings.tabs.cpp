// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../kind.hpp"
#include "views.hotkeys.hpp"
#include "views.settings.colours.hpp"
#include "views.settings.hpp"
#include "views.settings.tabs.hpp"

namespace {
using namespace SOUND;
using VIEWS::TABS::Tab;

constexpr STRING::Hot THEMED[] = {"settings.themed",     "settings.own",
                                  "settings.shaded",     "settings.shade",
                                  "settings.theme.note", "settings.colours",
                                  "settings.moved",      "settings.motion"};
constexpr STRING::Hot LISTED[] = {"settings.keys"};
constexpr STRING::Hot HEARD[] = {
  "settings.system.head",      "settings.system.0",
  "settings.system.1",         "settings.system.2",
  "settings.system.3",         "settings.system.4",
  "settings.buffered",         "settings.buffer.64",
  "settings.buffer.128",       "settings.buffer.256",
  "settings.buffer.512",       "settings.buffer.1024",
  "settings.buffer.64.time",   "settings.buffer.128.time",
  "settings.buffer.256.time",  "settings.buffer.512.time",
  "settings.buffer.1024.time", "settings.device",
  "settings.outputs.head",     "settings.outputs",
  "settings.inputs.head",      "settings.inputs",
  "settings.offset.head",      "settings.offset",
  "settings.offset.unit",      "settings.offset.measure",
  "settings.cache.head",       "settings.cache.used",
  "settings.cache.off",        "settings.cache.1",
  "settings.cache.4",          "settings.cache.16",
  "settings.cache.clear"};
static_assert(SOUND::KIND::named(THEMED));
static_assert(SOUND::KIND::named(LISTED));
static_assert(SOUND::KIND::named(HEARD));
constexpr STRING::Hot PLATE = "{}.plate";

struct Dress {
  STRING::Hot plate = "", label = "";
};

constexpr Dress RESTING = {"tab", "tabword"};
constexpr Dress STANDING = {"standing", "standingword"};

auto pages() -> Vector<Tab> & {
  static Vector<Tab> held = {
    {"settings.theme.tab", ::THEMED, VIEWS::COLOURS::stood,
     VIEWS::COLOURS::turned},
    {"settings.keys.tab", ::LISTED, VIEWS::HOTKEYS::stood,
     VIEWS::HOTKEYS::turned},
    {"settings.audio.tab", ::HEARD, VIEWS::AUDIO::stood, VIEWS::AUDIO::turned}};
  return held;
}

Whole standing = VIEWS::TABS::THEME;

void tabbed(GUI::Handle page, const Tab &tab, Flag on) {
  const Dress &dress = on ? ::STANDING : ::RESTING;
  const String plate = std::format(::PLATE, tab.id);
  GUI::set(page, plate.c_str(), GUI::Style{dress.plate});
  GUI::set(page, tab.id, GUI::Style{dress.label});
  for (STRING::Hot id : tab.shows) GUI::set(page, id, GUI::Visibility{on});
}

}  // namespace

auto SOUND::VIEWS::TABS::offer(const Tab &tab) -> Flag {
  ::pages().push_back(tab);
  return true;
}

void SOUND::VIEWS::TABS::paged(GUI::Handle page, Whole tab) {
  ::standing = tab;
  for (Whole at = 0; at < ::pages().size(); ++at)
    ::tabbed(page, ::pages()[at], at == tab);
  ::pages()[tab].stood(page);
}

void SOUND::VIEWS::TABS::turned(GUI::Handle page) {
  for (Whole at = 0; at < ::pages().size(); ++at)
    if (GUI::GET::clicked(page, ::pages()[at].id)) paged(page, at);
  ::pages()[::standing].turn(page);
}
