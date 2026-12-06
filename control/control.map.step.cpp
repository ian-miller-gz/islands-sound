// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../plugin.hpp"
#include "control.map.hpp"

namespace {
using namespace SOUND;

constexpr Float END = 1.0f;
constexpr Float NUMBER = END / Float(CONTROL::LOUDEST);
constexpr Float TOP = END - NUMBER;

}  // namespace

auto SOUND::CONTROL::MAP::stepped(
  const AUDIO::PLUGIN::Control &control, Float value) -> Float {
  const Float span = control.most - control.least;
  const Float at =
    span > 0.0f
      ? std::clamp(PLUGIN::placed(control, value) / PLUGIN::FULL, 0.0f, ::TOP)
      : 0.0f;
  return std::abs(scaled(control, at + ::NUMBER) - scaled(control, at));
}
