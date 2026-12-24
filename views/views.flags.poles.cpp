// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.flags.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HANDLE = "grip";
constexpr STRING::Hot PLATE = "panel";
constexpr STRING::Hot WORDED = "label";
constexpr STRING::Hot INK = "flagword", FAINT = "muted";
constexpr Float ABOVE = 0.5f, FLOWN = 5.5f;
constexpr Float HALVED = 2.0f, ORIGIN = 0.0f;
constexpr Float INSET = 3.0f;
constexpr Float PAD = 1.0f;

struct Strip {
  GUI::Position at;
  Float deep = 0.0f;
};

auto mast(const String &id) -> String { return id + "." + VIEWS::MAST; }

auto measured(const String &strip) -> Strip {
  const GUI::Handle page = VIEWS::document();
  return {
    GUI::GET::position(page, strip.c_str()),
    GUI::GET::measured(page, strip.c_str()).h};
}

void dressed(const String &id, STRING::Hot dress, Float depth) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Style{dress});
  GUI::set(page, id.c_str(), GUI::Depth{depth});
}

void laid(const String &id, Flag shown, GUI::Position at, GUI::Extent size) {
  const GUI::Handle page = VIEWS::document();
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (id != VIEWS::carried()) GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), size);
}

}  // namespace

void SOUND::VIEWS::hoist(
  const String &strip, const String &id, STRING::Hot dress, Flag worded,
  const String &key, Flag still) {
  const GUI::Handle page = document();
  GUI::NODES::create(
    page, region(strip).c_str(), still ? ::PLATE : ::HANDLE, id.c_str());
  if (!still) TOOLTIPS::note(page, id, key);
  ::dressed(id, dress, ::FLOWN);
  GUI::set(page, id.c_str(), GUI::Axis{.across = true});
  GUI::set(page, id.c_str(), GUI::Clipping{true});
  const String pole = ::mast(id);
  GUI::NODES::create(page, id.c_str(), ::PLATE, pole.c_str());
  ::dressed(pole, dress, ::ABOVE);
  if (!worded) return;
  const String name = id + "." + NAMED;
  GUI::NODES::create(page, id.c_str(), ::WORDED, name.c_str());
  GUI::set(page, name.c_str(), GUI::Style{still ? ::FAINT : ::INK});
  GUI::set(page, name.c_str(), GUI::Size{LETTERED});
  GUI::set(page, name.c_str(), GUI::Position{::INSET, ::PAD});
}

void SOUND::VIEWS::strike(const String &id, Flag worded) {
  const GUI::Handle page = document();
  if (worded) GUI::NODES::remove(page, (id + "." + NAMED).c_str());
  GUI::NODES::remove(page, ::mast(id).c_str());
  GUI::NODES::remove(page, id.c_str());
}

void SOUND::VIEWS::fly(
  const String &strip, const String &id, const Flight &flight) {
  const ::Strip seat = ::measured(strip);
  const Float hung = flight.free ? HOIST : ::ORIGIN;
  const Float lift =
    (flight.free && flight.above ? -HOIST : HOIST) * Float(flight.tier);
  const Float west =
    seat.at.x + flight.place - (flight.closing ? flight.wide : ::ORIGIN);
  const Float top = seat.at.y + flight.down;
  const Float north =
    flight.above ? top - HOIST - lift + hung : top + seat.deep + lift;
  const Float reach =
    (flight.above ? seat.deep - hung : seat.deep / ::HALVED) + lift;
  ::laid(id, flight.shown, {west, north}, {flight.wide, HOIST});
  GUI::set(
    document(), id.c_str(), GUI::Axis{.across = true, .free = flight.free});
  ::laid(
    ::mast(id), flight.shown,
    {flight.closing ? flight.wide - POLE : ::ORIGIN,
     flight.above ? HOIST : -reach},
    {POLE, reach});
  if (flight.worded)
    GUI::set(
      document(), (id + "." + NAMED).c_str(),
      GUI::Extent{flight.wide - ::INSET * ::HALVED, HOIST});
}
