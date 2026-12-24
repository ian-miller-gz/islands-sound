// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../timeline.hpp"
#include "commands.ride.hpp"

auto SOUND::COMMANDS::RIDE::unrolled(
  const Stock &stock, const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> Vector<Turn> {
  const Whole cycle = INVENTORY::length(stock);
  const Whole closes = clip.from + clip.frames;
  if (cycle == 0 || closes <= cycle) return stock.turns;
  Vector<Turn> turns;
  for (Whole opens = 0; opens < closes; opens += cycle)
    for (Turn turn : stock.turns) {
      turn.at += opens;
      if (turn.at < closes) turns.push_back(turn);
    }
  return turns;
}

auto SOUND::COMMANDS::RIDE::within(
  const Stroke &stroke, const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Stroke {
  const Whole closes = std::min(stroke.to, clip.at + clip.frames);
  Stroke part = {
    .from = std::max(stroke.from, clip.at) - clip.at + clip.from,
    .to = closes - clip.at + clip.from,
    .after = stroke.after};
  const Turn *carried = nullptr;
  for (const Turn &point : stroke.points) {
    if (point.at < clip.at) carried = &point;
    if (point.at < clip.at || point.at >= closes) continue;
    part.points.push_back(point);
    part.points.back().at += clip.from - clip.at;
  }
  if (carried == nullptr) return part;
  Turn opens = *carried;
  opens.value = TIMELINE::valued(stroke.points, opens.number, clip.at);
  opens.at = part.from;
  part.points.insert(part.points.begin(), opens);
  return part;
}
