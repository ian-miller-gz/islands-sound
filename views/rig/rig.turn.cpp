// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "../views.ask.hpp"
#include "../views.letters.hpp"
#include "rig.hpp"
#include "rig.typed.hpp"

namespace {
using namespace SOUND;
namespace RIG = SOUND::VIEWS::RIG;

constexpr Float SIDES = 2.0f;

auto ring(GUI::Handle page, STRING::Hot id, const GUI::Extent &box) -> Float {
  if (GUI::GET::dial(page, id).graphic != GUI::Dial::DIAL) return 0.0f;
  return box.h - GUI::GET::border(page, id);
}

auto run(GUI::Handle page, STRING::Hot id) -> Float {
  const GUI::Extent box = GUI::GET::extent(page, id);
  return box.w - ::ring(page, id, box) - ::SIDES * GUI::GET::pad(page, id);
}

void typed(
  GUI::Handle page, const String &dial, const RIG::Source &source,
  const AUDIO::PLUGIN::Control &published) {
  if (String(GUI::GET::editing(page)) == dial) {
    const String whole = RIG::worded(published, source.read());
    RIG::open(page, dial, whole, RIG::fitted(page, dial, whole));
  }
  if (!GUI::GET::committed(page, dial.c_str())) return;
  GUI::edit(page, "");
  const String run = GUI::GET::text(page, dial.c_str());
  const RIG::Reading reading = RIG::reading(published, run);
  const String said = RIG::refused(published, run, reading);
  if (!said.empty()) VIEWS::TOLD::say(TEXT::get(source.name) + ": " + said);
  if (reading.read) source.write(reading.value);
}

}  // namespace

auto SOUND::VIEWS::RIG::fitted(
  GUI::Handle page, const String &dial, const String &whole) -> String {
  const String cut = LETTERS::cropped(
    whole, ::run(page, dial.c_str()), GUI::GET::size(page, dial.c_str()));
  GUI::TIP::note(page, dial.c_str(), cut == whole ? String() : whole);
  return cut;
}

void SOUND::VIEWS::RIG::turn(
  GUI::Handle page, const String &cell, const Source &source, Float column) {
  const String dial = cell + "." + DIALLED;
  const AUDIO::PLUGIN::Control published = source.published();
  const Flag choice = source.choice || listed(published);
  const Float room = GUI::GET::measured(page, cell.c_str()).w;
  seat(
    page, cell,
    {.column = column, .room = room, .listed = choice, .broad = true});
  title(page, cell, TEXT::get(source.name));
  GUI::Dial worn = dressed(page, published);
  if (choice) worn.graphic = GUI::Dial::DIAL;
  GUI::set(page, dial.c_str(), worn);
  thrown(
    page, dial, choice ? AUDIO::PLUGIN::Control{} : published, source.read());
  ::typed(page, dial, source, published);
  if (GUI::GET::dialled(page, dial.c_str())) {
    source.write(read(published, GUI::GET::value(page, dial.c_str())));
    if (!typing(page, dial)) return;
    const String whole = worded(published, source.read());
    return fill(page, dial, fitted(page, dial, whole));
  }
  const Float value = source.read();
  const String said = worded(published, value);
  draw(
    page, cell,
    {.published = published, .value = value, .choice = choice, .said = said});
}
