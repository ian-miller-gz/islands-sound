// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../views.letters.hpp"
#include "rig.hpp"

namespace {
using namespace SOUND;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot ARROW = " ▼";
constexpr Float SIDES = 2.0f;
constexpr Float DROP = 2.0f;

auto run(GUI::Handle page, const String &door) -> Float {
  const Float letter = GUI::GET::size(page, door.c_str());
  return GUI::GET::extent(page, door.c_str()).w -
         ::SIDES * GUI::GET::pad(page, door.c_str()) -
         ::DROP * VIEWS::LETTERS::ADVANCE * letter;
}

}  // namespace

auto SOUND::VIEWS::RIG::cut(
  GUI::Handle page, const String &cell, const String &whole) -> String {
  const String door = cell + "." + STEPPED;
  return LETTERS::cropped(
    whole, ::run(page, door), GUI::GET::size(page, door.c_str()));
}

auto SOUND::VIEWS::RIG::chosen(
  GUI::Handle page, const String &cell, const AUDIO::PLUGIN::Control &published,
  Float value) -> Flag {
  if (!listed(published)) return false;
  wear(page, cell, published, value);
  return true;
}

void SOUND::VIEWS::RIG::wear(
  GUI::Handle page, const String &cell, const AUDIO::PLUGIN::Control &published,
  Float value) {
  const String door = cell + "." + STEPPED, dial = cell + "." + DIALLED;
  const String whole = published.labels[stepped(published, value)];
  const String cut = RIG::cut(page, cell, whole);
  GUI::set(page, door.c_str(), GUI::Visibility{true});
  GUI::set(page, door.c_str(), GUI::Text{cut + ::ARROW});
  GUI::TIP::note(page, door.c_str(), cut == whole ? String() : whole);
  GUI::TIP::note(page, dial.c_str(), String());
  if (String(GUI::GET::editing(page)) != dial)
    GUI::set(page, dial.c_str(), GUI::Text{String()});
}

auto SOUND::VIEWS::RIG::asked(GUI::Handle page, const String &cell) -> Flag {
  const String door = cell + "." + STEPPED, dial = cell + "." + DIALLED;
  if (String(GUI::GET::editing(page)) == dial && GUI::GET::seated(page))
    GUI::edit(page, "");
  return GUI::GET::clicked(page, door.c_str());
}

void SOUND::VIEWS::RIG::stand(
  GUI::Handle page, const String &dial, const AUDIO::PLUGIN::Control &published,
  Float value) {
  if (read(published, GUI::GET::value(page, dial.c_str())) == value) return;
  GUI::set(page, dial.c_str(), GUI::Value{drawn(published, value)});
}
