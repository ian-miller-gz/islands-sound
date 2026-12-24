// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.probe.hpp"

#include <algorithm>

#include "../pace.hpp"

namespace {
using namespace SOUND;

constexpr Whole ROOM = 6 * RATE;

constexpr Whole BEFORE = RATE / 20, AFTER = RATE * 3 / 5;

Vector<Float> room;
Whole opens = 0;
THREADS::Shared<Whole> filled{0};
THREADS::Shared<Flag> begun{false};

}  // namespace

void SOUND::CONTROL::PROBE::begin() {
  ::room.resize(::ROOM);
  ::filled.store(0);
  ::begun.store(true);
}

void SOUND::CONTROL::PROBE::end() { ::begun.store(false); }

void SOUND::CONTROL::PROBE::taken(
  const AUDIO::Sample *from, Whole frames, Whole lanes, Whole at) {
  if (!::begun.load()) return;
  const Whole stood = ::filled.load();
  if (stood == 0) ::opens = at;
  const Whole room = std::min(frames, ::ROOM - stood);
  for (Whole frame = 0; frame < room; ++frame) {
    Float sum = 0.0f;
    for (Whole lane = 0; lane < lanes; ++lane)
      sum += Float(from[frame * lanes + lane]) / SCALE;
    ::room[stood + frame] = sum;
  }
  ::filled.store(stood + room);
}

auto SOUND::CONTROL::PROBE::reaches(Whole count) -> Flag {
  const Whole stood = ::filled.load();
  return stood == ::ROOM || (stood != 0 && ::opens + stood >= count);
}

auto SOUND::CONTROL::PROBE::late(const Vector<Whole> &due) -> Vector<Integer> {
  const Vector<Float> sound(
    ::room.begin(), ::room.begin() + Integer(::filled.load()));
  Vector<Integer> delays;
  for (const Whole count : due) {
    if (count < ::opens) continue;
    const Whole at = count - ::opens;
    const Whole place =
      PACE::CLICK::found(sound, at - std::min(at, ::BEFORE), at + ::AFTER);
    if (place != NONE) delays.push_back(Integer(place) - Integer(at));
  }
  return delays;
}
