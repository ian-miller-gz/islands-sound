// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <span>

#include "../kind.hpp"
#include "views.hotkeys.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot THEMED[] = {
  "settings.themed", "settings.own", "settings.shaded", "settings.shade"};
constexpr STRING::Hot LISTED[] = {"settings.keys"};
constexpr STRING::Hot HEARD[] = {
  "settings.buffered",         "settings.buffer.64",
  "settings.buffer.128",       "settings.buffer.256",
  "settings.buffer.512",       "settings.buffer.1024",
  "settings.buffer.64.time",   "settings.buffer.128.time",
  "settings.buffer.256.time",  "settings.buffer.512.time",
  "settings.buffer.1024.time", "settings.device"};
static_assert(SOUND::KIND::named(THEMED));
static_assert(SOUND::KIND::named(LISTED));
static_assert(SOUND::KIND::named(HEARD));
constexpr STRING::Hot PLATE = "{}.plate";

struct Dress {
  STRING::Hot plate = "", label = "";
};

constexpr Dress RESTING = {"tab", "tabword"};
constexpr Dress STANDING = {"standing", "standingword"};

void idle(GUI::Handle) {}

struct Tab {
  STRING::Hot id = "";
  std::span<const STRING::Hot> shows;
  void (*stood)(GUI::Handle page) = ::idle;
  void (*turn)(GUI::Handle page) = ::idle;
};

const Tab PAGES[] = {
  {"settings.theme.tab", ::THEMED},
  {"settings.keys.tab", ::LISTED, VIEWS::HOTKEYS::stood,
   VIEWS::HOTKEYS::turned},
  {"settings.audio.tab", ::HEARD, VIEWS::AUDIO::stood, VIEWS::AUDIO::turned}};

Whole standing = VIEWS::TABS::THEME;

void tabbed(GUI::Handle page, const Tab &tab, Flag on) {
  const Dress &dress = on ? ::STANDING : ::RESTING;
  const String plate = std::format(::PLATE, tab.id);
  GUI::set(page, plate.c_str(), GUI::Style{dress.plate});
  GUI::set(page, tab.id, GUI::Style{dress.label});
  for (STRING::Hot id : tab.shows) GUI::set(page, id, GUI::Visibility{on});
}

}  // namespace

void SOUND::VIEWS::TABS::paged(GUI::Handle page, Whole tab) {
  ::standing = tab;
  for (Whole at = 0; at < std::size(::PAGES); ++at)
    ::tabbed(page, ::PAGES[at], at == tab);
  ::PAGES[tab].stood(page);
}

void SOUND::VIEWS::TABS::turned(GUI::Handle page) {
  for (Whole at = 0; at < std::size(::PAGES); ++at)
    if (GUI::GET::clicked(page, ::PAGES[at].id)) paged(page, at);
  ::PAGES[::standing].turn(page);
}
