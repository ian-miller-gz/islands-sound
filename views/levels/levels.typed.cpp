// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../graph.hpp"
#include "../../stage.hpp"
#include "../rig/rig.hpp"
#include "../rig/rig.typed.hpp"
#include "../views.ask.hpp"
#include "levels.internal.hpp"

namespace {
using namespace SOUND;
namespace LEVELS = SOUND::VIEWS::LEVELS;
namespace RIG = SOUND::VIEWS::RIG;

struct Open {
  Address whose;
  String seat;
  Flag shown = false;
};
VIEWS::Sided<Open> begun;

auto titled(const Address &address) -> String {
  return GRAPH::INSTANCE::named(address.node, address.parameter);
}

void carried(GUI::Handle page, const String &id) {
  const String run = GUI::GET::text(page, ::begun().seat.c_str());
  const GUI::Caret caret = GUI::GET::caret(page, ::begun().seat.c_str());
  if (GUI::edit(page, id.c_str()) != 0) return;
  GUI::set(page, id.c_str(), GUI::Text{run});
  GUI::set(page, id.c_str(), caret);
  ::begun().seat = id;
}

void opened(GUI::Handle page, const String &id, const Address &address) {
  Open &held = ::begun();
  if (held.seat != id && RIG::typing(page, id))
    held = {.whose = address, .seat = id};
  if (held.seat.empty() || !CONTROL::same(held.whose, address)) return;
  if (held.seat != id && RIG::typing(page, held.seat)) ::carried(page, id);
  held.shown = held.shown || held.seat == id;
}

void entered(const Address &address, const String &run) {
  const Float stands = LEVELS::value(address);
  Float value = 0.0f;
  if (run == STAGE::spoken(address.parameter, stands)) return;
  if (STAGE::read(address.parameter, run, value))
    return LEVELS::put(address, value);
  const AUDIO::PLUGIN::Control published = LEVELS::described(address);
  const RIG::Reading reading = RIG::reading(published, run);
  const String refused = RIG::refused(published, run, reading);
  if (!refused.empty()) VIEWS::TOLD::say(::titled(address) + ": " + refused);
  if (reading.read) LEVELS::put(address, reading.value);
}

}  // namespace

void SOUND::VIEWS::LEVELS::typed(
  GUI::Handle page, const String &id, const Address &address) {
  ::opened(page, id, address);
  if (!GUI::GET::committed(page, id.c_str())) return;
  GUI::edit(page, "");
  const Address whose = ::begun().seat == id ? ::begun().whose : address;
  ::entered(whose, GUI::GET::text(page, id.c_str()));
}

void SOUND::VIEWS::LEVELS::closed(GUI::Handle page) {
  Open &held = ::begun();
  if (held.seat.empty()) return;
  if (!held.shown && RIG::typing(page, held.seat)) GUI::edit(page, "");
  if (!RIG::typing(page, held.seat)) held.seat.clear();
  held.shown = false;
}
