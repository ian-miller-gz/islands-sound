// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>
#include <numeric>

#include "piano.bench.hpp"

namespace {
using namespace SOUND;

constexpr Whole WHOLE = 4;
constexpr Whole BAR = PULSES * WHOLE;
constexpr char OVER = '/';

}  // namespace

auto SOUND::VIEWS::ROLL::RUNGS::lasting(Whole pulses) -> String {
  for (Whole index = 0; index <= CLIMBED; ++index)
    if (rung(index).pulses == pulses) return rung(index).name;
  const Whole shared = std::max<Whole>(std::gcd(pulses, ::BAR), 1);
  return std::format("{}/{}", pulses / shared, ::BAR / shared);
}

auto SOUND::VIEWS::ROLL::RUNGS::counted(
  const String &text, Whole snap, Float held) -> Float {
  const Whole over = text.find(::OVER);
  if (over == String::npos) return std::strtof(text.c_str(), nullptr);
  const Float upper = std::strtof(text.c_str(), nullptr);
  const Float span = spanned(text.substr(over + 1)) * upper;
  if (span <= 0.0f || snap == 0) return held;
  return std::max(std::round(span / Float(snap)), KEPT::SHORTEST);
}
