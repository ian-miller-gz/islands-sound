// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../plugin.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;
using COMMANDS::RIDE::Ridden;
using COMMANDS::RIDE::Stroke;
using CONTROL::Take;

struct Reading {
  const Take &take;
  const Ridden &ridden;
  Vector<Stroke> strokes;
  Whole pass = 0;
  Flag down = false;
  Float value = 0.0f;
};

auto closes(const Take &take, Whole pass) -> Whole {
  const CONTROL::Pass &one = take.passes[pass];
  return one.at + CONTROL::ended(take, pass) - one.elapsed;
}

void point(Reading &reading, Whole at) {
  reading.strokes.back().points.push_back(
    {.at = at,
     .number = reading.ridden.address.parameter,
     .value = reading.value});
}

void begun(Reading &reading, Whole at) {
  reading.strokes.push_back({.from = at, .to = at});
  reading.down = true;
}

void shut(Reading &reading, Whole at) {
  Stroke &stroke = reading.strokes.back();
  stroke.to = std::max(at, stroke.from + 1);
  reading.down = false;
}

void carried(Reading &reading, Whole elapsed) {
  const Whole reached = CONTROL::passed(reading.take, elapsed);
  while (reading.pass < reached) {
    const Flag held = reading.down;
    if (held) ::shut(reading, ::closes(reading.take, reading.pass));
    ++reading.pass;
    if (!held) continue;
    ::begun(reading, reading.take.passes[reading.pass].at);
    ::point(reading, reading.take.passes[reading.pass].at);
  }
}

void fetched(Reading &reading, const CONTROL::Turned &move) {
  ::carried(reading, move.at);
  const Whole at = CONTROL::placed(reading.take, move.at);
  const Float travel = PLUGIN::placed(reading.ridden.control, move.value);
  if (move.lifted) {
    if (!reading.down) return;
    ::shut(reading, at);
    return reading.strokes.back().after.push_back(travel);
  }
  if (!reading.down) ::begun(reading, at);
  reading.value = travel;
  ::point(reading, at);
}

}  // namespace

auto SOUND::COMMANDS::RIDE::strokes(
  const CONTROL::Take &take, const Ridden &ridden) -> Vector<Stroke> {
  Reading reading = {.take = take, .ridden = ridden};
  for (const CONTROL::Turned &move : take.turned)
    if (CONTROL::same(move.address, ridden.address)) ::fetched(reading, move);
  ::carried(reading, take.frames);
  if (reading.down) ::shut(reading, ::closes(take, take.passes.size() - 1));
  for (Stroke &stroke : reading.strokes)
    stroke.points = thinned(stroke.points, ridden.control.steps != 0);
  return reading.strokes;
}
