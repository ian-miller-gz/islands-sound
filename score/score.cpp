// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "score.doors.hpp"

namespace {

constexpr SOUND::Exact MINUTE = 60.0;
constexpr SOUND::Exact HALF = 0.5;

auto sooner(const SOUND::Note &one, const SOUND::Note &other) -> Flag {
  return one.at < other.at;
}

}  // namespace

auto SOUND::SCORE::framed(Whole pulses, Float tempo) -> Whole {
  if (tempo <= 0) return 0;
  const Exact beats = Exact(pulses) * ::MINUTE * Exact(RATE);
  return static_cast<Whole>(beats / (Exact(tempo) * Exact(PULSES)));
}

auto SOUND::SCORE::pulsed(Whole frames, Float tempo) -> Whole {
  if (tempo <= 0) return 0;
  const Exact beats = Exact(frames) * Exact(tempo) * Exact(PULSES);
  return static_cast<Whole>(beats / (::MINUTE * Exact(RATE)) + ::HALF);
}

auto SOUND::SCORE::write(Score &score, const Note &note) -> Whole {
  const auto after =
    std::upper_bound(score.notes.begin(), score.notes.end(), note, ::sooner);
  const auto landed = static_cast<Whole>(after - score.notes.begin());
  score.notes.insert(after, note);
  return landed;
}
