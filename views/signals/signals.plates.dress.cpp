// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../kind.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot POINT = "point";
constexpr STRING::Hot CHOSEN = "pointchosen";

auto picked() -> Map<Whole, Flag> {
  Map<Whole, Flag> rows;
  for (const Whole row : VIEWS::SIGNALS::chosen()) rows[row] = true;
  return rows;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::dressed(STRING::Hot stem) -> String {
  return String(stem) + KIND::spoken(paged());
}

void SOUND::VIEWS::SIGNALS::placed(GUI::Handle page) {
  const String field = board();
  const String skins[] = {dressed(::POINT), dressed(::CHOSEN)};
  const Map<Whole, Flag> held = ::picked();
  const Float wide = VIEWS::SIGNALS::wide();
  const Float deep = VIEWS::SIGNALS::deep();
  const Vector<Point> &laid = shown();
  const Flag carried = carrying(page);
  for (Whole row = 0; row < laid.size(); ++row) {
    const String id = GUI::SAC::SEAT::named(field.c_str(), row);
    GUI::set(page, id.c_str(), GUI::Style{skins[held.contains(row)].c_str()});
    if (carried && GUI::SAC::CARRY::GET::dragged(page, id.c_str())) continue;
    GUI::set(
      page, id.c_str(),
      GUI::Position{
        across(laid[row].at) - wide * HALF,
        down(laid[row].value) - deep * HALF});
    GUI::set(page, id.c_str(), GUI::Extent{wide, deep});
  }
}
