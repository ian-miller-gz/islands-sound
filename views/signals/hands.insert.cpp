// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <optional>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../inventory.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Point;

const CONSTANTS::Constant NEAR{
  "signals.line.reach", "Reach of a curve line", 5.0f, 1.0f, 40.0f};
const CONSTANTS::Constant STILL{
  "signals.click.slack", "Travel of a click", 3.0f, 0.0f, 20.0f};
constexpr STRING::Hot INSERTED = "insert";
std::optional<GUI::Position> opened;

auto bare(const String &id) -> Flag {
  return GUI::SAC::SEAT::row(id, VIEWS::SIGNALS::board().c_str()) == NONE &&
         VIEWS::SIGNALS::handled(id) == NONE;
}

auto still(const GUI::Position &at, const GUI::NGA::Ask &lift) -> Flag {
  return std::hypot(
           (lift.x - at.x) * VIEWS::SIGNALS::scaled(),
           (lift.y - at.y) * VIEWS::SIGNALS::sunk()) <= ::STILL;
}

auto covering(Whole frame) -> Whole {
  const Vector<Point> &rows = VIEWS::SIGNALS::shown();
  for (Whole row = 0; row < rows.size(); ++row)
    if (
      rows[row].index != NONE && rows[row].high <= rows[row].low &&
      rows[row].at <= frame && frame < rows[row].until)
      return row;
  return NONE;
}

auto level(Whole row, Whole frame) -> Float {
  const Vector<Point> &rows = VIEWS::SIGNALS::shown();
  const Point &point = rows[row];
  const Whole next = VIEWS::SIGNALS::closed(rows, row);
  if (next == NONE) return point.value;
  const Float part = Float(frame - point.at) / Float(point.until - point.at);
  return point.value +
         (rows[next].value - point.value) *
           SHAPE::reading(point.shape, part, VIEWS::SIGNALS::bowed(rows, row));
}

void laid(Whole row, Whole at) {
  const Point point = VIEWS::SIGNALS::shown()[row];
  const VIEWS::SIGNALS::Aim aim = VIEWS::SIGNALS::aimed(at);
  if (at <= point.at || at >= point.until || aim.stock != point.stock) return;
  const Whole local = VIEWS::SIGNALS::inside(aim, at);
  if (VIEWS::SIGNALS::covered(aim.stock, local) != NONE) return;
  const VIEWS::SIGNALS::Row laying = {local, ::level(row, at), point.shape};
  HISTORY::begin();
  HISTORY::take(aim.stock, INVENTORY::held().stocks[aim.stock]);
  if (VIEWS::SIGNALS::write(aim.stock, laying) && point.bend != 0.0f)
    INVENTORY::bend(
      aim.stock, VIEWS::SIGNALS::covered(aim.stock, local), point.bend);
  HISTORY::wrote(::INSERTED, aim.stock, INVENTORY::held().stocks[aim.stock]);
  HISTORY::end();
}

void clicked(const GUI::NGA::Ask &lift) {
  const Whole frame = VIEWS::SIGNALS::framed(lift.x);
  const Whole row = ::covering(frame);
  if (row == NONE) return;
  const Float height = VIEWS::SIGNALS::down(::level(row, frame));
  if (std::abs(height - lift.y) * VIEWS::SIGNALS::sunk() > ::NEAR) return;
  ::laid(row, VIEWS::SIGNALS::settled(frame));
}

}  // namespace

void SOUND::VIEWS::SIGNALS::insert(GUI::Handle page) {
  if (!continuous() || !GUI::SAC::STROKE::GET::mode(page).empty())
    return ::opened.reset();
  const String field = board();
  const GUI::NGA::Ask press = GUI::NGA::GET::pressed(page, field.c_str());
  if (!press.board.empty()) ::opened = GUI::Position{press.x, press.y};
  const GUI::NGA::Ask lift = GUI::NGA::GET::lifted(page, field.c_str());
  if (lift.board.empty()) return;
  const Flag click = ::opened && ::still(*::opened, lift);
  ::opened.reset();
  if (click && ::bare(String(GUI::GET::hover(page)))) ::clicked(lift);
}
