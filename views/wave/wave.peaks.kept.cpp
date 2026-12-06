// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "wave.overs.hpp"
#include "wave.peaks.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

using Shape = auto (*)(Float value) -> Float;

constexpr Float DECADE = 20.0f;

auto linear(Float value) -> Float { return value; }

auto decibels(Float value) -> Float {
  const Float level = ::DECADE * std::log10(std::abs(value));
  const Float lifted =
    std::max(level - WAVE::FLOOR, WAVE::ORIGIN) / -WAVE::FLOOR;
  return std::copysign(std::min(lifted, WAVE::FULL), value);
}

constexpr Shape SHAPES[] = {::linear, ::decibels};

}  // namespace

auto SOUND::VIEWS::WAVE::shaped(Float value, Whole level) -> Float {
  return ::SHAPES[level](value);
}

void SOUND::VIEWS::WAVE::renew(Kept &kept, Float deep, Whole level) {
  const STRING::Hot ink = show().ink;
  if (kept.deep == deep && kept.level == level && kept.ink == ink) return;
  kept = {.deep = deep, .level = level, .ink = ink};
}

void SOUND::VIEWS::WAVE::forget(Kept &kept, Whole count) {
  if (kept.columns.size() > count) kept.columns.resize(count);
}

auto SOUND::VIEWS::WAVE::worn(const Kept &kept, Whole at, const Column &column)
  -> Flag {
  return at < kept.columns.size() && kept.columns[at] == column;
}

void SOUND::VIEWS::WAVE::keep(Kept &kept, Whole at, const Column &column) {
  if (at >= kept.columns.size()) kept.columns.resize(at + 1);
  kept.columns[at] = column;
}
