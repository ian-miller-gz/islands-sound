// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "peaks.internal.hpp"

namespace {
using namespace SOUND;

auto piece(Whole at, Whole left) -> Whole {
  const Whole into = at % PEAKS::GRAIN;
  if (into == 0 && left >= PEAKS::GRAIN) return left - left % PEAKS::GRAIN;
  return std::min(PEAKS::GRAIN - into, left);
}

}  // namespace

auto SOUND::PEAKS::joined(
  const Peak &one, Whole first, const Peak &two, Whole second) -> Peak {
  const Float frames = Float(first + second);
  return {
    std::min(one.least, two.least), std::max(one.most, two.most),
    (one.power * Float(first) + two.power * Float(second)) / frames};
}

auto SOUND::PEAKS::exact(
  const Take &take, const Level &level, Whole from, Whole frames) -> Peak {
  Peak whole;
  for (Whole gone = 0; gone < frames;) {
    const Whole run = ::piece(from + gone, frames - gone);
    const Peak one = PEAKS::peak(take, level, from + gone, run);
    whole = gone == 0 ? one : joined(whole, gone, one, run);
    gone += run;
  }
  return whole;
}
