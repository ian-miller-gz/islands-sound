// SPDX-License-Identifier: AGPL-3.0-or-later
#include "signals.panel.hpp"
#include "signals.runs.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODE = "draw";
constexpr STRING::Hot LAYS = "place";
constexpr STRING::Hot DRAW = "signals.draw";
constexpr STRING::Hot PICK = "signals.pick";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

VIEWS::WINDOWS::Each<Flag> drawing{false};
VIEWS::WINDOWS::Each<Whole> shape{NONE};

auto worded() -> STRING::Hot {
  return VIEWS::SIGNALS::continuous() ? ::MODE : ::LAYS;
}

void taken(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::PICK)) ::drawing() = false;
  if (GUI::GET::clicked(page, ::DRAW)) {
    ::drawing() = true;
    ::shape() = NONE;
  }
  const Vector<VIEWS::SIGNALS::Shape> &family = VIEWS::SIGNALS::shapes();
  for (Whole row = 0; row < family.size(); ++row) {
    if (!GUI::GET::clicked(page, family[row].id)) continue;
    ::drawing() = true;
    ::shape() = row;
  }
}

void worn(GUI::Handle page) {
  const Whole stands = VIEWS::SIGNALS::EASEL::standing();
  const Flag pencil = ::drawing();
  GUI::set(page, ::PICK, GUI::Style{pencil ? ::PLAIN : ::MARKED});
  GUI::set(
    page, ::DRAW, GUI::Style{pencil && stands == NONE ? ::MARKED : ::PLAIN});
  const Vector<VIEWS::SIGNALS::Shape> &family = VIEWS::SIGNALS::shapes();
  const Flag shown = VIEWS::SIGNALS::continuous();
  for (Whole row = 0; row < family.size(); ++row) {
    GUI::set(
      page, family[row].id,
      GUI::Style{pencil && stands == row ? ::MARKED : ::PLAIN});
    GUI::set(page, family[row].id, GUI::Visibility{shown});
  }
}

}  // namespace

void SOUND::VIEWS::SIGNALS::drawn(Flag pencil) {
  ::drawing() = pencil;
  if (pencil) ::shape() = NONE;
}

auto SOUND::VIEWS::SIGNALS::EASEL::drawing() -> Flag { return ::drawing(); }

auto SOUND::VIEWS::SIGNALS::EASEL::standing() -> Whole {
  return continuous() ? ::shape() : NONE;
}

void SOUND::VIEWS::SIGNALS::EASEL::doors() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::taken(page);
  ::worn(page);
}

void SOUND::VIEWS::SIGNALS::EASEL::stand(GUI::Handle page) {
  const String held = board();
  VIEWS::draw(
    ::drawing()
      ? GUI::SAC::STROKE::
          Mode{held.c_str(), ::worded(), {across(grain()), STEP}, GUI::SAC::STROKE::Mode::BOARD}
      : GUI::SAC::STROKE::Mode{});
  GUI::SAC::CARRY::watch(
    page, ::drawing() ? GUI::SAC::CARRY::Watch{} : watched());
}
