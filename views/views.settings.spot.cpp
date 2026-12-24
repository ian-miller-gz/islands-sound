// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <numbers>

#include "views.settings.colours.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PARTS[] = {
  "settings.ground.{}", "settings.accent.{}", "settings.highlight.{}"};
constexpr Float RADIAN = std::numbers::pi_v<Float> / 180.0f;
constexpr Float WHOLE = 1.0f;

auto hole(DRESS::Main which) -> Float {
  return which == DRESS::Main::GROUND ? 0.0f : VIEWS::COLOURS::PICKERS::HOLE;
}

}  // namespace

auto SOUND::VIEWS::COLOURS::PICKERS::named(DRESS::Main which, STRING::Hot part)
  -> String {
  return std::vformat(
    ::PARTS[static_cast<Whole>(which)], std::make_format_args(part));
}

auto SOUND::VIEWS::COLOURS::PICKERS::spot(
  DRESS::Main which, const DRESS::Pick &pick) -> Spot {
  const Float hole = ::hole(which);
  const Float far = hole + (::WHOLE - hole) * pick.full;
  return {
    far * std::cos(pick.hue * ::RADIAN), -far * std::sin(pick.hue * ::RADIAN)};
}

auto SOUND::VIEWS::COLOURS::PICKERS::pick(
  DRESS::Main which, const Spot &spot, Float light) -> DRESS::Pick {
  const Float hole = ::hole(which);
  const Float far = std::hypot(spot.x, spot.y);
  const Float full = std::clamp((far - hole) / (::WHOLE - hole), 0.0f, ::WHOLE);
  return {std::atan2(-spot.y, spot.x) / ::RADIAN, full, light};
}
