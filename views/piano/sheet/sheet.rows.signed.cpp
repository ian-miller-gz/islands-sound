// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../piano.across.hpp"
#include "../piano.weights.hpp"
#include "sheet.bars.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr Float NEAR = RATIO::LEAD - RATIO::HEAD - ROLL::HALF;

auto lead(const SHEET::Bar &bar) -> Float {
  const Float count = Float(std::abs(SHEET::gamut(bar.key).fifths));
  return RATIO::CLEF + SHEET::aired(bar) + count * RATIO::BENT;
}

auto timed(const SHEET::Bar &bar) -> Float {
  if (!bar.metred) return 0.0f;
  return 2.0f * (RATIO::SIGNED + SHEET::stamped(bar));
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::stamped(const Bar &bar) -> Float {
  const Whole digits = std::max(
    std::to_string(bar.numerator).size(),
    std::to_string(bar.denominator).size());
  return RATIO::DIGIT * Float(digits) - RATIO::BEARING;
}

auto SOUND::VIEWS::ROLL::SHEET::aired(const Bar &bar) -> Float {
  return gamut(bar.key).fifths == 0 ? 0.0f : RATIO::SIGNED;
}

auto SOUND::VIEWS::ROLL::SHEET::headed(
  const Sheet &sheet, Whole bar, Float size) -> Float {
  const Bar &one = sheet.bars[bar];
  const Flag struck = sheet.source.drums && !one.metred;
  const Float signs = struck ? RATIO::STROKED : ::lead(one);
  const Float ink = inset(sheet, size) / SPACES + signs + ::timed(one);
  return (ink + RATIO::CLEAR - ::NEAR) * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::changed(const Sheet &sheet, Whole bar)
  -> Float {
  const Bar &one = sheet.bars[bar];
  const Flag keyed = one.keyed && bar != 0;
  if (!keyed && !one.metred) return 0.0f;
  Float wide = RATIO::SIGNED + ::timed(one);
  if (keyed) wide += lettered(closing(sheet.bars[bar - 1]), one.key);
  return wide * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::cleared(const Sheet &sheet, Whole bar)
  -> Float {
  const Float signs = changed(sheet, bar);
  return signs == 0.0f ? signs : signs + (RATIO::CLEAR - ::NEAR) * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::warned(const Sheet &sheet, const Row &row)
  -> Float {
  if (row.last >= sheet.bars.size() || sheet.bars[row.last].spare) return 0.0f;
  const Float signs = changed(sheet, row.last);
  return signs == 0.0f ? signs : signs + RATIO::SIGNED * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::final(const Sheet &sheet, Whole bar) -> Flag {
  const Vector<Bar> &bars = sheet.bars;
  const Flag last = bar + 1 == bars.size() || bars[bar + 1].spare;
  return last && !bars[bar].spare;
}

auto SOUND::VIEWS::ROLL::SHEET::reached(const Sheet &sheet, Whole bar)
  -> Float {
  const Float thin = FENCE::THICK + FENCE::APART;
  if (sheet.bars[bar].closes) return thin + FENCE::DOTS + FENCE::SPOT;
  return final(sheet, bar) ? thin + HALF * WEIGHTS::BAR : 0.0f;
}
