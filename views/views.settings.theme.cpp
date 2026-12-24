// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.frame.hpp"
#include "views.motion.hpp"
#include "views.plates.hpp"
#include "views.settings.colours.hpp"
#include "views.offset.hpp"
#include "views.settings.hpp"
#include "views.settled.hpp"
#include "views.trial.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot OWNED = "theme";
constexpr STRING::Hot SHADED = "shade";
constexpr STRING::Hot OWN = "own";
constexpr STRING::Hot LAUNCHED = "launcher";
constexpr STRING::Hot NIGHT = "dark";
constexpr STRING::Hot DAY = "light";
constexpr STRING::Hot UP = "up";
constexpr STRING::Hot DOWN = "down";
constexpr STRING::Hot KEPT = "kept";
constexpr STRING::Hot LAUNCHER = "configs/launcher.yaml";

Flag own = false;
String worn;

auto named(GUI::Theme shade) -> String {
  return shade == GUI::DARK ? NIGHT : DAY;
}

void written() {
  VIEWS::KEPT::put(::OWNED, ::own ? ::OWN : ::LAUNCHED);
  VIEWS::KEPT::put(::SHADED, ::worn);
}

void wear(const String &shade) {
  if (shade == ::NIGHT) GUI::theme(GUI::DARK);
  if (shade == ::DAY) GUI::theme(GUI::LIGHT);
}

}  // namespace

auto SOUND::VIEWS::owned() -> Flag { return ::own; }

void SOUND::VIEWS::owned(Flag on) {
  ::own = on;
  ::written();
}

void SOUND::VIEWS::settled() {
  ::own = KEPT::get(::OWNED) == ::OWN;
  ::wear(::own ? KEPT::get(::SHADED) : KEPT::get(::LAUNCHER, ::OWNED));
  ::worn = ::named(GUI::GET::theme());
  COLOURS::settled();
  AUDIO::settled();
  OFFSET::settled();
  MOTION::settled();
}

void SOUND::VIEWS::remembered() {
  if (TRIAL::standing()) return;
  const String now = ::named(GUI::GET::theme());
  if (now == ::worn) return;
  ::worn = now;
  if (::own) ::written();
}

void SOUND::VIEWS::settings(SHELL::Session &session) {
  const String trial = TRIAL::standing()
                         ? std::format(" {} {}", ::KEPT, ::named(TRIAL::kept()))
                         : String();
  session.print(
    std::format(
      "settings theme {} shade {} plate {}{}", ::own ? ::OWN : ::LAUNCHED,
      ::named(GUI::GET::theme()), VIEWS::asking() ? ::UP : ::DOWN, trial));
  session.print(COLOURS::told());
}
