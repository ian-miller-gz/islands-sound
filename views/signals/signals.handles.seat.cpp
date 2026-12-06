// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../shape.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr Float ROOM = 32.0f;

}  // namespace

auto SOUND::VIEWS::SIGNALS::bendable(const Vector<Point> &rows, Whole row)
  -> Flag {
  if (row >= rows.size() || rows[row].index == NONE) return false;
  if (closed(rows, row) == NONE) return false;
  return across(rows[row].until - rows[row].at) * scaled() >= ::ROOM;
}

auto SOUND::VIEWS::SIGNALS::middle(
  const Vector<Point> &rows, Whole row, GUI::Extent size) -> GUI::Position {
  const Point &next = rows[closed(rows, row)];
  const Float opens = down(rows[row].value);
  const Float rise = down(next.value) - opens;
  const Float part = SHAPE::reading(rows[row].shape, HALF, bowed(row));
  const Float west = across(rows[row].at);
  const Float east = across(rows[row].until);
  return {(west + east - size.w) * HALF, opens + rise * part - size.h * HALF};
}
