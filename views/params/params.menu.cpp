// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../control.hpp"
#include "../views.automate.hpp"
#include "../views.menu.acts.hpp"
#include "params.internal.hpp"
#include "params.menu.hpp"
#include "params.map.hpp"
#include "params.overruled.hpp"
#include "params.paced.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot ROWS = "params.rows";
constexpr STRING::Hot RESETS = "menu.params.reset";
constexpr STRING::Hot TYPES = "menu.params.type";
constexpr STRING::Hot ARMS = "menu.params.arm";
constexpr STRING::Hot DISARMS = "menu.params.disarm";
constexpr STRING::Hot NUMBERS = "menu.params.number";
constexpr STRING::Hot RESTORES = "menu.params.restore";
constexpr STRING::Hot RELEASES = "menu.params.release";

auto stands(Whole) -> Flag {
  const Vector<RACK::Row> rows = RACK::rows();
  const Whole row = RACK::asked();
  return row < rows.size() && !RACK::head(rows[row]) && !RACK::paced(rows[row]);
}

template <auto ACT>
auto held(Whole) {
  return ACT(RACK::asked());
}

auto row() -> RACK::Row { return RACK::rows()[RACK::asked()]; }

void reset(Whole n) {
  if (::stands(n)) RACK::moved(::row(), RACK::described(::row()).resting);
}

void type(Whole n) {
  const GUI::Handle page = VIEWS::document();
  const String seat = RACK::celled(page, RACK::planned(page), RACK::asked());
  if (!::stands(n) || seat.empty()) return;
  if (VIEWS::RIG::listed(RACK::described(::row())))
    return RACK::raise(page, seat + "." + RACK::STEPPED, ::row());
  const String cell = seat + "." + RACK::DIALLED;
  if (GUI::edit(page, cell.c_str()) != 0) return;
  const Whole end = GUI::GET::text(page, cell.c_str()).size();
  GUI::set(page, cell.c_str(), GUI::Caret{.at = end, .from = 0});
}

auto idle(Whole n) -> Flag {
  return ::stands(n) && !RACK::listening(::row()) &&
         CONTROL::MAP::bound(::row()).number == NONE;
}

auto engaged(Whole n) -> Flag { return ::stands(n) && !::idle(n); }

void arm(Whole n) {
  if (::stands(n)) CONTROL::MAP::arm(::row());
}

void assign(Whole n) {
  if (::idle(n)) RACK::type(::row());
}

void disarm(Whole n) {
  if (::stands(n)) CONTROL::MAP::disarm(::row());
}

const Vector<VIEWS::MENU::Act> DIALS = {
  {.word = ::RESETS, .act = ::reset, .shown = ::stands},
  {.word = ::TYPES, .act = ::type, .shown = ::stands},
  {.word = ::ARMS, .act = ::arm, .shown = ::idle},
  {.word = ::NUMBERS, .act = ::assign, .shown = ::idle},
  {.word = ::DISARMS, .act = ::disarm, .shown = ::engaged},
  {.word = ::RESTORES,
   .act = ::held<RACK::HELD::restore>,
   .shown = ::held<RACK::HELD::overridden>},
  {.word = ::RELEASES,
   .act = ::held<RACK::HELD::release>,
   .shown = ::held<RACK::HELD::scripted>},
  {.word = VIEWS::AUTOMATE::MAKES,
   .act = ::held<RACK::AUTOMATED::open>,
   .shown = ::held<RACK::AUTOMATED::offered>},
  {.word = VIEWS::AUTOMATE::SHOWS,
   .act = ::held<RACK::AUTOMATED::open>,
   .shown = ::held<RACK::AUTOMATED::standing>}};

}  // namespace

void SOUND::VIEWS::RACK::menu(GUI::Handle page) {
  static const Vector<VIEWS::MENU::Act> acts = [] {
    Vector<VIEWS::MENU::Act> all = ::DIALS;
    for (const VIEWS::MENU::Act &act : RACK::plugged()) all.push_back(act);
    return all;
  }();
  VIEWS::MENU::offer(page, ::ROWS, acts);
}
