// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "../stage.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEARD = "why.heard";
constexpr STRING::Hot DEAF = "why.deaf";
constexpr STRING::Hot HEARD_WHOLE = "why.heard.master";
constexpr STRING::Hot DEAF_WHOLE = "why.deaf.master";

auto spoken(Float peak) -> String {
  const Float level = std::round(STAGE::loud(peak));
  return std::format("{:.0f}", level == 0.0f ? 0.0f : level);
}

}  // namespace

auto SOUND::DIAGNOSIS::loudest(const Vector<Vector<Float>> &lanes) -> Float {
  Float peak = 0.0f;
  for (const Vector<Float> &lane : lanes)
    for (const Float sample : lane) peak = std::max(peak, std::abs(sample));
  return peak;
}

auto SOUND::DIAGNOSIS::audible(
  const String &name, Float own, Float master, Flag stood) -> Cause {
  const Flag whole = name.empty();
  const STRING::Hot heard = whole ? ::HEARD_WHOLE : ::HEARD;
  const STRING::Hot deaf = whole ? ::DEAF_WHOLE : ::DEAF;
  return {
    .key = stood ? heard : deaf,
    .said = whole ? Vector<String>{::spoken(master)}
                  : Vector<String>{name, ::spoken(own), ::spoken(master)},
    .place = stood ? NOWHERE : SETTINGS,
    .heard = true};
}
