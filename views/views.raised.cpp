// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "developer/developer.hpp"
#include "views.raised.hpp"
#include "views.settings.hpp"
#include "views.split.regions.hpp"

namespace {
using namespace SOUND;

struct Plate {
  STRING::Hot panel = "";
  VIEWS::Chord own;
};

constexpr VIEWS::Chord BARE = {};

constexpr Plate PLATES[] = {
  {"settings.ask", VIEWS::SETTINGS::SUMMONED},
  {"export.ask"},
  {"scan.ask"},
  {"file.ask"},
  {"shelf.ask"},
  {"files.ask"},
  {"preset.ask"},
  {"sing.ask"},
  {"recovery.ask"},
  {"left.ask"},
  {"ask"}};

GUI::Handle held = GUI::NONE;

auto standing(const Plate &plate) -> Flag {
  return GUI::GET::visibility(VIEWS::WINDOWS::face(), plate.panel);
}

auto fits(const VIEWS::Chord &own, const VIEWS::Chord &chord) -> Flag {
  return own == chord;
}

auto fits(const VIEWS::Chord &own, const INPUT::KEYS::Event &key) -> Flag {
  return VIEWS::matched(own, key);
}

template <typename Struck>
auto owning(const Struck &struck) -> Flag {
  return std::ranges::any_of(::PLATES, [&](const Plate &plate) {
    return plate.own != ::BARE && ::fits(plate.own, struck) &&
           ::standing(plate);
  });
}

auto wanted() -> GUI::Handle {
  return SOUND::VIEWS::RAISED::up() ? VIEWS::WINDOWS::face() : GUI::NONE;
}

auto pressing() -> Flag {
  const GUI::Handle twin = VIEWS::SPLIT::second();
  return GUI::GET::held(VIEWS::SPLIT::home()) ||
         (twin != GUI::NONE && GUI::GET::held(twin));
}

}  // namespace

auto SOUND::VIEWS::RAISED::up() -> Flag {
  return std::ranges::any_of(::PLATES, ::standing);
}

auto SOUND::VIEWS::RAISED::owned(const Chord &chord) -> Flag {
  return ::owning(chord);
}

auto SOUND::VIEWS::RAISED::owned(const INPUT::KEYS::Event &key) -> Flag {
  return ::owning(key);
}

void SOUND::VIEWS::RAISED::hold() {
  if (DEVELOPER::hold()) {
    ::held = GUI::NONE;
    return;
  }
  const GUI::Handle now = ::wanted();
  if (now == ::held) return;
  if (!up() && ::pressing()) return;
  if (now != GUI::NONE)
    GUI::claim(now, true);
  else
    GUI::claim(::held, false);
  ::held = now;
}
