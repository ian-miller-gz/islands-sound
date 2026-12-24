// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../stage.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr Float SIDE = 63.0f, TEN = 10.0f;

constexpr Float DECIBELS = 40.0f;

auto loud(Float volume, Float expression) -> Float {
  const Float share = volume / SONG::VOICED * (expression / SONG::OPEN);
  if (share <= 0.0f) return STAGE::SILENT;
  return std::clamp(
    ::DECIBELS * std::log10(share), STAGE::SILENT, STAGE::LOUDEST);
}

void kept(Vector<Turn> &course, Whole at, Float value) {
  if (!course.empty() && course.back().at == at)
    course.back().value = value;
  else if (course.empty() || course.back().value != value)
    course.push_back({.at = at, .value = value});
}

auto settled(const Vector<Turn> &course, Float rest) -> Vector<Turn> {
  Vector<Turn> whole;
  if (course.empty() || course.front().at != 0)
    whole.push_back({.value = rest});
  for (const Turn &turn : course) ::kept(whole, turn.at, turn.value);
  if (whole.size() == 1 && whole.front().value == rest) return {};
  return whole;
}

}  // namespace

auto SOUND::COMMANDS::SONG::levelled(const Vector<Turn> &turns)
  -> Vector<Turn> {
  Float volume = VOICED, expression = OPEN;
  Vector<Turn> course;
  for (const Turn &turn : turns) {
    if (turn.number != VOLUME && turn.number != EXPRESSION) continue;
    (turn.number == VOLUME ? volume : expression) = turn.value;
    ::kept(course, turn.at, ::loud(volume, expression));
  }
  return ::settled(course, STAGE::UNITY);
}

auto SOUND::COMMANDS::SONG::panned(const Vector<Turn> &turns) -> Vector<Turn> {
  Vector<Turn> course;
  for (const Turn &turn : turns)
    if (turn.number == PAN)
      ::kept(
        course, turn.at,
        std::clamp(
          (turn.value - CENTRED) / ::SIDE * STAGE::RIGHT, STAGE::LEFT,
          STAGE::RIGHT));
  return ::settled(course, STAGE::CENTRE);
}

auto SOUND::COMMANDS::SONG::bent(const Vector<Turn> &bends) -> Vector<Turn> {
  return ::settled(bends, 0.0f);
}

auto SOUND::COMMANDS::SONG::volumed(Float decibels) -> Float {
  if (decibels <= STAGE::SILENT) return 0.0f;
  return std::min(VOICED * std::pow(::TEN, decibels / ::DECIBELS), OPEN);
}

auto SOUND::COMMANDS::SONG::centred(Float pan) -> Float {
  return CENTRED + pan / STAGE::RIGHT * ::SIDE;
}
