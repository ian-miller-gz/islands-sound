// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.internal.hpp"
#include "views.raised.hpp"
#include "views.settings.hpp"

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
  {"preset.ask"},
  {"recovery.ask"},
  {"ask"}};

Flag held = false;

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
  const Flag now = up();
  if (now == ::held) return;
  ::held = now;
  GUI::claim(WINDOWS::face(), now);
}
