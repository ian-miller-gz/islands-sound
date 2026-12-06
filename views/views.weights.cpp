// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "views.weights.hpp"

namespace {

constexpr Float LEAST = 1.0f, STILL = 0.0f;

}  // namespace

auto SOUND::VIEWS::WEIGHTS::snapped(Float face) -> Float {
  const Float scale = GFX::TEXT::GET::scale();
  return scale <= ::STILL ? face : std::round(face * scale) / scale;
}

auto SOUND::VIEWS::WEIGHTS::hair() -> Float {
  const Float scale = GFX::TEXT::GET::scale();
  return scale <= ::STILL ? HAIR : std::min(HAIR, ::LEAST / scale);
}

auto SOUND::VIEWS::WEIGHTS::whole(Float face) -> Float {
  const Float scale = GFX::TEXT::GET::scale();
  return scale <= ::STILL ? face : std::max(snapped(face), ::LEAST / scale);
}
