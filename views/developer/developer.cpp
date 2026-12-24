// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.settings.hpp"
#include "../views.windows.hpp"
#include "developer.panel.hpp"
#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

constexpr STRING::Hot LAYOUT = "developer.gui";
constexpr STRING::Hot KEY = "developer", ON = "on", OFF = "off";

String folder;
GUI::Handle document = GUI::NONE;
Flag on = false;
Whole born = 0, laid = 0;

void lower() {
  if (::document != GUI::NONE) GUI::remove(::document);
  ::document = GUI::NONE;
}

void lettered() {
  const Whole generation = GUI::GET::generation(::document);
  if (::born == generation) return;
  ::born = generation;
  TEXT::lay(::document);
  DEVELOPER::paged(DEVELOPER::paged());
}

void relaid() {
  if (::laid == PROPOSALS::stamp()) return;
  ::laid = PROPOSALS::stamp();
  DEVELOPER::LAID::all();
}

void begun() {
  DEVELOPER::SHEET::open(::folder);
  PROPOSALS::open();
  ::relaid();
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::open(STRING::Hot assets) {
  ::folder = assets;
  ::on = KEPT::get(::KEY) == ::ON;
  if (::on) ::begun();
}

void SOUND::VIEWS::DEVELOPER::close() { ::lower(); }

auto SOUND::VIEWS::DEVELOPER::standing() -> Flag { return ::on; }

auto SOUND::VIEWS::DEVELOPER::panel() -> GUI::Handle {
  if (::on && ::document == GUI::NONE) {
    ::document = GUI::mount(::folder.c_str(), ::LAYOUT);
    ::born = 0;
  }
  if (::document != GUI::NONE) ::lettered();
  return ::document;
}

void SOUND::VIEWS::DEVELOPER::stand(Flag on) {
  if (::on == on) return;
  PROPOSALS::settle();
  ::on = on;
  KEPT::put(::KEY, on ? ::ON : ::OFF);
  if (on) return ::begun();
  ::lower();
  choose({});
  LAID::all();
  ::laid = 0;
}

void SOUND::VIEWS::DEVELOPER::frame() {
  if (::document == GUI::NONE) return;
  PICK::frame();
  PANEL::keys();
  PANEL::head();
  if (::document == GUI::NONE) return;
  PANEL::control();
  PANEL::style();
  PANEL::constants();
  PANEL::changes();
  if (!GUI::GET::held(::document) && !GUI::GET::seated(::document))
    PROPOSALS::settle();
  ::relaid();
}
