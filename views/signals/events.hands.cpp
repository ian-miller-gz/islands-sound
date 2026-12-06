// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../views.events.hpp"
#include "signals.events.keys.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
namespace EVENTS = SOUND::VIEWS::SIGNALS::EVENTS;

struct Press {
  GUI::NGA::Ask pressed, lifted;
  Flag activated = false;
};

auto snapped(Float x) -> Whole {
  return SIGNALS::stamped(
    Integer(std::lround(x / SIGNALS::across(SIGNALS::grain()))));
}

auto fresh(GUI::Handle page, const Press &press) -> Flag {
  return !press.pressed.board.empty() && press.pressed.target.empty() &&
         !GUI::SAC::STROKE::GET::mode(page).empty();
}

void opened(GUI::Handle page, const Press &press) {
  const Whole at = ::snapped(press.pressed.x);
  const SIGNALS::Aim aim = SIGNALS::aimed(at);
  if (aim.stock == NONE) return;
  EVENTS::seat(
    page, GUI::GET::spot(page).x,
    {.stock = aim.stock, .local = SIGNALS::inside(aim, at)});
}

auto doubled(GUI::Handle, const Press &press) -> Flag {
  return press.activated;
}

void retyped(GUI::Handle page, const Press &) {
  const Vector<STRING::Cold> ids =
    GUI::NGA::GET::selections(page, EVENTS::STRIP);
  const Vector<EVENTS::Mark> marks = EVENTS::gathered();
  const Whole n =
    ids.empty() ? NONE : GUI::SAC::SEAT::row(String(ids[0]), EVENTS::MARK);
  if (n < marks.size())
    EVENTS::seat(page, GUI::GET::origin(page, ids[0].c_str()).x, marks[n]);
}

auto carried(GUI::Handle, const Press &press) -> Flag {
  return !press.lifted.target.empty();
}

void moved(GUI::Handle page, const Press &press) {
  EVENTS::forget();
  const Vector<EVENTS::Mark> marks = EVENTS::gathered();
  const Whole n =
    GUI::SAC::SEAT::row(String(press.lifted.target), EVENTS::MARK);
  if (n >= marks.size()) return;
  const String id = GUI::SAC::SEAT::named(EVENTS::MARK, n);
  const Whole at = ::snapped(GUI::GET::position(page, id.c_str()).x);
  const SIGNALS::Aim aim = SIGNALS::aimed(at);
  if (aim.stock == NONE || at == marks[n].at) return;
  HISTORY::begin();
  VIEWS::unevented(marks[n].stock, marks[n].local);
  VIEWS::evented(aim.stock, SIGNALS::inside(aim, at), marks[n].text);
  HISTORY::end();
}

struct Outcome {
  Flag (*test)(GUI::Handle page, const Press &press);
  void (*act)(GUI::Handle page, const Press &press);
};

constexpr Outcome OUTCOMES[] = {
  {::fresh, ::opened}, {::doubled, ::retyped}, {::carried, ::moved}};

}  // namespace

void SOUND::VIEWS::SIGNALS::EVENTS::hands(GUI::Handle page, Flag open) {
  const ::Press press = {
    GUI::NGA::GET::pressed(page, STRIP), GUI::NGA::GET::lifted(page, STRIP),
    GUI::GET::activated(page, STRIP)};
  for (const ::Outcome &row : ::OUTCOMES)
    if (open && row.test(page, press)) row.act(page, press);
  keyed(page, open);
}
