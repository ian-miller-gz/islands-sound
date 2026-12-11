// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.beams.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Float FULL = ROLL::SPACE * ROLL::STAFF::SCALE;
constexpr Float INKED = ROLL::HALF * ROLL::INK.wide * ROLL::EM;

auto reach() -> Float { return ::INKED * ROLL::HEADS::side() / ::FULL; }

}  // namespace

auto SOUND::VIEWS::ROLL::STAFF::anchored(const Stem &stem) -> Float {
  const Float middle = SYSTEMS::placed(stem.at).x + HALF * SPACE;
  const Float reach = ::reach();
  const Float sides[] = {
    middle + reach - WEIGHTS::drawn(WEIGHTS::Across{WEIGHTS::STEM}),
    middle - reach};
  return sides[stem.foot];
}

auto SOUND::VIEWS::ROLL::STAFF::topped(const Stem &stem) -> Float {
  return SYSTEMS::placed(stem.at).y;
}
