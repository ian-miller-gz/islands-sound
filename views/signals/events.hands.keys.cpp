// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../views.events.hpp"
#include "../views.keys.hpp"
#include "signals.events.keys.hpp"

namespace {
using namespace SOUND;
namespace EVENTS = SOUND::VIEWS::SIGNALS::EVENTS;

constexpr STRING::Hot ENTRY = "signals.events.entry";
constexpr STRING::Hot NOTICE = "signals.notice";
constexpr STRING::Hot PANEL = "signals";
constexpr VIEWS::Chord DELETES = {.action = INPUT::KEYS::DELETE};
constexpr VIEWS::Chord ERASES = {.action = INPUT::KEYS::ERASE};

struct Entry {
  Flag open = false;
  Whole stock = NONE, at = 0;
};
VIEWS::Sided<Entry> entry;

void closed(GUI::Handle page) {
  ::entry() = {};
  GUI::set(page, ::ENTRY, GUI::Visibility{false});
  GUI::set(page, ::NOTICE, GUI::Text{""});
  if (GUI::GET::editing(page) == ::ENTRY) GUI::edit(page, "");
}

void committed(GUI::Handle page) {
  if (!GUI::GET::committed(page, ::ENTRY)) return;
  const String refusal = VIEWS::evented(
    ::entry().stock, ::entry().at, String(GUI::GET::text(page, ::ENTRY)));
  if (refusal.empty()) return ::closed(page);
  GUI::set(page, ::NOTICE, GUI::Text{refusal});
}

void erased(GUI::Handle page) {
  const Vector<STRING::Cold> ids =
    GUI::NGA::GET::selections(page, EVENTS::STRIP);
  if (ids.empty()) return;
  if (!VIEWS::chorded(::DELETES) && !VIEWS::chorded(::ERASES)) return;
  const Vector<EVENTS::Mark> marks = EVENTS::gathered();
  HISTORY::begin();
  for (const STRING::Cold &id : ids) {
    const Whole n = GUI::SAC::SEAT::row(String(id), EVENTS::MARK);
    if (n < marks.size()) VIEWS::unevented(marks[n].stock, marks[n].local);
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Selected{false});
  }
  HISTORY::end();
}

}  // namespace

void SOUND::VIEWS::SIGNALS::EVENTS::seat(
  GUI::Handle page, Float x, const Mark &mark) {
  const GUI::Position panel = GUI::GET::origin(page, ::PANEL);
  const Float spare =
    GUI::GET::measured(page, STRIP).h - GUI::GET::measured(page, ::ENTRY).h;
  const Float y = GUI::GET::origin(page, STRIP).y + spare * HALF;
  ::entry() = {true, mark.stock, mark.local};
  GUI::set(page, ::ENTRY, GUI::Position{x - panel.x, y - panel.y});
  GUI::set(page, ::ENTRY, GUI::Visibility{true});
  GUI::set(page, ::ENTRY, GUI::Text{mark.text});
  GUI::set(page, ::NOTICE, GUI::Text{""});
  GUI::edit(page, ::ENTRY);
  GUI::set(page, ::ENTRY, GUI::Caret{mark.text.size(), mark.text.size()});
}

void SOUND::VIEWS::SIGNALS::EVENTS::keyed(GUI::Handle page, Flag open) {
  if (::entry().open && (!open || VIEWS::escaped())) return ::closed(page);
  if (::entry().open) ::committed(page);
  ::erased(page);
}
