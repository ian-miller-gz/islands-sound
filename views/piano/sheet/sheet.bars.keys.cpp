// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ratios.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr Whole EIGHTHS = 8, THREE = 3;
}

auto SOUND::VIEWS::ROLL::SHEET::compound(Whole numerator, Whole denominator)
  -> Flag {
  return denominator >= ::EIGHTHS && numerator % ::THREE == 0 && numerator != 0;
}

auto SOUND::VIEWS::ROLL::SHEET::held(const Vector<Bar> &bars, Whole at)
  -> Whole {
  const auto next = std::ranges::upper_bound(bars, at, {}, &Bar::at);
  return next == bars.begin() ? 0 : Whole(next - bars.begin()) - 1;
}

auto SOUND::VIEWS::ROLL::SHEET::alike(const Key &one, const Key &two) -> Flag {
  return one.tonic == two.tonic && one.scale == two.scale;
}

auto SOUND::VIEWS::ROLL::SHEET::standing(const Bar &bar, Whole at)
  -> const Key & {
  const auto next = std::ranges::upper_bound(bar.turns, at, {}, &Turn::at);
  return next == bar.turns.begin() ? bar.key : std::prev(next)->key;
}

auto SOUND::VIEWS::ROLL::SHEET::closing(const Bar &bar) -> const Key & {
  return standing(bar, bar.length);
}

auto SOUND::VIEWS::ROLL::SHEET::lettered(const Key &was, const Key &now)
  -> Float {
  const Integer fifths = gamut(now).fifths, before = gamut(was).fifths;
  if (fifths == before) return 0.0f;
  const Integer count = fifths == 0 ? before : fifths;
  return Float(std::abs(count)) * RATIO::BENT;
}
