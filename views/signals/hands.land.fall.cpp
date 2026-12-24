// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/seat.hpp>

#include "signals.land.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Fall;
using VIEWS::SIGNALS::Point;
using VIEWS::SIGNALS::Shift;

auto framed(Float x) -> Whole {
  return VIEWS::SIGNALS::framed(
    x + VIEWS::SIGNALS::wide() * VIEWS::SIGNALS::HALF);
}

auto crossed(const Point &point) -> Integer {
  const VIEWS::SIGNALS::Row held =
    VIEWS::SIGNALS::row(point.stock, point.index);
  if (held.at == NONE) return 0;
  return Integer(held.at) - Integer(point.at);
}

auto moved(Whole at, Integer by) -> Whole {
  const Integer wanted = Integer(at) + by;
  return wanted <= 0 ? 0 : Whole(wanted);
}

auto held(const Vector<Fall> &falls, const Point &point) -> Flag {
  return std::ranges::any_of(falls, [&point](const Fall &one) {
    return one.stock == point.stock && one.index == point.index;
  });
}

void fell(Vector<Fall> &falls, const Point &point, const Shift &shift) {
  if (point.index == NONE || ::held(falls, point)) return;
  const VIEWS::SIGNALS::Row standing =
    VIEWS::SIGNALS::row(point.stock, point.index);
  if (standing.at == NONE) return;
  const Whole at = ::moved(point.at, shift.at);
  falls.push_back(
    {point.stock, point.index, at, ::moved(at, ::crossed(point)),
     std::clamp(point.value + shift.value, 0.0f, Float(VIEWS::SIGNALS::FULL)),
     standing.shape, point.bend});
}

auto sorted(Vector<Fall> falls) -> Vector<Fall> {
  std::sort(falls.begin(), falls.end(), [](const Fall &one, const Fall &other) {
    return one.index > other.index;
  });
  return falls;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::up(Float y) -> Float {
  const Float level = (y + deep() * HALF) / STEP;
  return std::clamp(Float(FULL) - std::round(level), 0.0f, Float(FULL));
}

auto SOUND::VIEWS::SIGNALS::shifted(
  const GUI::SAC::CARRY::Drop &hand, const Point &held) -> Shift {
  return {
    Integer(VIEWS::SIGNALS::settled(::framed(hand.at.x))) - Integer(held.at),
    up(hand.at.y) - held.value};
}

auto SOUND::VIEWS::SIGNALS::fallen(
  const Vector<GUI::SAC::CARRY::Drop> &drops, const Point &held, Whole leader,
  const Shift &shift) -> Vector<Fall> {
  const String field = board();
  const Vector<Point> &drawn = shown();
  Vector<Fall> falls;
  for (const GUI::SAC::CARRY::Drop &drop : drops) {
    const Whole row = GUI::SAC::SEAT::row(String(drop.id), field.c_str());
    if (row == leader) ::fell(falls, held, shift);
    if (row != leader && row < drawn.size()) ::fell(falls, drawn[row], shift);
  }
  return ::sorted(falls);
}

auto SOUND::VIEWS::SIGNALS::fallen(
  const Vector<Whole> &rows, const Shift &shift) -> Vector<Fall> {
  const Vector<Point> &drawn = shown();
  Vector<Fall> falls;
  for (const Whole row : rows)
    if (row < drawn.size()) ::fell(falls, drawn[row], shift);
  return ::sorted(falls);
}
