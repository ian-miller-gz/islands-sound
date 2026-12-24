// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../shape.hpp"
#include "../timeline.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;
using COMMANDS::RIDE::Stroke;

auto ruling(const Vector<Turn> &own, Whole at) -> const Turn * {
  const Turn *found = nullptr;
  for (const Turn &point : own)
    if (point.at <= at) found = &point;
  return found;
}

auto next(const Vector<Turn> &own, Whole at) -> Whole {
  for (const Turn &point : own)
    if (point.at > at) return point.at;
  return NONE;
}

auto straight(const Turn &point) -> Flag {
  return point.shape == SHAPE::HOLD ||
         (point.shape == SHAPE::LINE && point.bend == 0.0f);
}

void kept(
  Vector<Turn> &into, const Vector<Turn> &own, Whole number, Whole from,
  Whole to) {
  const Turn *rules = ::ruling(own, from);
  if (rules == nullptr || to <= from) return;
  const auto stood = [&](Whole at, Whole shape) {
    into.push_back(
      {.at = at,
       .number = number,
       .value = TIMELINE::valued(own, number, at),
       .shape = shape});
  };
  if (::straight(*rules) || to == NONE) return stood(from, rules->shape);
  for (Whole at = from; at < to; at += CONTROL::GRAIN) stood(at, SHAPE::LINE);
}

void before(
  Vector<Turn> &into, const Vector<Turn> &own, Whole number, Whole from) {
  const Turn *rules = ::ruling(own, from);
  if (rules == nullptr || from == 0 || rules->shape == SHAPE::HOLD) return;
  if (rules->at + 1 >= from) return;
  if (!::straight(*rules)) {
    const Whole opens = rules->at;
    into.pop_back();
    ::kept(into, own, number, opens, from - 1);
  }
  into.push_back(
    {.at = from - 1,
     .number = number,
     .value = TIMELINE::valued(own, number, from - 1),
     .shape = SHAPE::HOLD});
}

void after(
  Vector<Turn> &into, const Vector<Turn> &own, Whole number,
  const Stroke &stroke) {
  if (std::ranges::contains(own, stroke.to, &Turn::at)) return;
  if (::ruling(own, stroke.to) != nullptr)
    return ::kept(into, own, number, stroke.to, ::next(own, stroke.to));
  for (const Float value : stroke.after)
    into.push_back({.at = stroke.to, .number = number, .value = value});
}

}  // namespace

auto SOUND::COMMANDS::RIDE::overlaid(
  const Vector<Turn> &stood, Whole number, const Stroke &stroke)
  -> Vector<Turn> {
  Vector<Turn> own, laid, whole;
  for (const Turn &point : stood)
    (point.number == number ? own : whole).push_back(point);
  for (const Turn &point : own)
    if (point.at < stroke.from) laid.push_back(point);
  ::before(laid, own, number, stroke.from);
  laid.insert(laid.end(), stroke.points.begin(), stroke.points.end());
  ::after(laid, own, number, stroke);
  for (const Turn &point : own)
    if (point.at >= stroke.to) laid.push_back(point);
  whole.insert(whole.end(), laid.begin(), laid.end());
  std::ranges::stable_sort(whole, {}, &Turn::at);
  return whole;
}
