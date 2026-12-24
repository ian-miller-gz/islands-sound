// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/seat.hpp>

#include "../views.pull.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
using SIGNALS::Point;

auto handed(GUI::Handle page, const String &id, Point point) -> Point {
  const GUI::Position at = GUI::GET::position(page, id.c_str());
  const Float x = at.x + SIGNALS::wide() * SIGNALS::HALF;
  const Float y = at.y + SIGNALS::deep() * SIGNALS::HALF;
  point.at = SIGNALS::framed(x);
  point.value = std::clamp(
    Float(SIGNALS::FULL) - y / SIGNALS::STEP, SIGNALS::ORIGIN,
    Float(SIGNALS::FULL));
  return point;
}

auto closing(const Vector<Point> &rows, Whole opens) -> Whole {
  Whole row = opens;
  while (row + 1 < rows.size() && rows[row + 1].stock == rows[row].stock &&
         rows[row + 1].at == rows[row].until)
    ++row;
  return row + 1;
}

void ordered(Vector<Point> &rows, Whole opens, Whole closes, Whole until) {
  std::stable_sort(
    rows.begin() + Integer(opens), rows.begin() + Integer(closes),
    [](const Point &one, const Point &two) { return one.at < two.at; });
  for (Whole row = opens; row < closes; ++row)
    rows[row].until = row + 1 < closes ? rows[row + 1].at : until;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::carrying(GUI::Handle page) -> Flag {
  return !GUI::SAC::CARRY::GET::carried(page).empty() &&
         !PULL::abandoned(board());
}

auto SOUND::VIEWS::SIGNALS::drawn() -> Vector<Point> {
  const GUI::Handle page = document();
  Vector<Point> rows = shown();
  if (!carrying(page)) return rows;
  const String field = board();
  const Vector<Point> stood = rows;
  for (Whole row = 0; row < rows.size(); ++row) {
    const String id = GUI::SAC::SEAT::named(field.c_str(), row);
    if (GUI::SAC::CARRY::GET::dragged(page, id.c_str()))
      rows[row] = ::handed(page, id, rows[row]);
  }
  for (Whole opens = 0; opens < stood.size();) {
    const Whole closes = ::closing(stood, opens);
    ::ordered(rows, opens, closes, stood[closes - 1].until);
    opens = closes;
  }
  return rows;
}
