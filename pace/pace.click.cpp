// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "../pace.hpp"

namespace {
using namespace SOUND;
namespace CLICK = SOUND::PACE::CLICK;

constexpr Float PITCH = 2000.0f, FALL = 40.0f;

constexpr Float CLEAR = 8.0f, LEAST = 0.02f;

constexpr Whole AGREE = 3;
constexpr Integer NEAR = RATE / 1000;

auto alike(const Vector<Float> &sound, Whole from) -> Float {
  Float sum = 0.0f;
  for (Whole frame = 0; frame < CLICK::LENGTH; ++frame)
    sum += sound[from + frame] * CLICK::shaped(frame);
  return std::abs(sum);
}

}  // namespace

auto SOUND::PACE::CLICK::shaped(Whole frame) -> Float {
  static const Vector<Float> shape = [] {
    Vector<Float> made;
    for (Whole at = 0; at < LENGTH; ++at)
      made.push_back(
        std::sin(
          2.0f * std::numbers::pi_v<Float> * ::PITCH * Float(at) /
          Float(RATE)) *
        std::exp(-Float(at) / ::FALL));
    return made;
  }();
  return frame < LENGTH ? shape[frame] : 0.0f;
}

auto SOUND::PACE::CLICK::found(
  const Vector<Float> &sound, Whole from, Whole to) -> Whole {
  if (sound.size() < LENGTH) return NONE;
  to = std::min(to, sound.size() - LENGTH);
  if (from >= to) return NONE;
  Float best = 0.0f, sum = 0.0f;
  Whole place = NONE;
  for (Whole at = from; at < to; ++at) {
    const Float like = ::alike(sound, at);
    sum += like;
    if (like <= best) continue;
    best = like;
    place = at;
  }
  const Float mean = sum / Float(to - from);
  return best >= ::LEAST && best >= mean * ::CLEAR ? place : NONE;
}

auto SOUND::PACE::CLICK::agreed(Vector<Integer> delays, Integer &delay)
  -> Flag {
  if (delays.size() < ::AGREE) return false;
  std::ranges::sort(delays);
  delay = delays[delays.size() / 2];
  return Whole(std::ranges::count_if(delays, [&](Integer one) {
           return std::abs(one - delay) <= ::NEAR;
         })) >= ::AGREE;
}
