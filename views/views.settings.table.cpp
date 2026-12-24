// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "views.settings.wheel.hpp"

namespace {

auto between(const GFX::Color &one, const GFX::Color &two, Float share)
  -> GFX::Color {
  return {
    std::lerp(one.r, two.r, share), std::lerp(one.g, two.g, share),
    std::lerp(one.b, two.b, share), 1.0f};
}

}  // namespace

SOUND::VIEWS::COLOURS::PICKERS::Table::Table(
  GUI::Theme shade, DRESS::Main which, Float light) {
  colors.reserve(HUES * (RINGS + 1));
  for (Whole hue = 0; hue < HUES; ++hue)
    for (Whole ring = 0; ring <= RINGS; ++ring)
      colors.push_back(
        DRESS::mixed(
          shade, which,
          {Float(hue) * TURN / Float(HUES), Float(ring) / Float(RINGS),
           light}));
}

auto SOUND::VIEWS::COLOURS::PICKERS::Table::at(Whole hue, Whole ring) const
  -> const GFX::Color & {
  return colors[(hue % HUES) * (RINGS + 1) + std::min(ring, RINGS)];
}

auto SOUND::VIEWS::COLOURS::PICKERS::Table::read(const DRESS::Pick &pick) const
  -> GFX::Color {
  const Float turn =
    (pick.hue < 0.0f ? pick.hue + TURN : pick.hue) * Float(HUES) / TURN;
  const Float far = pick.full * Float(RINGS);
  const auto hue = static_cast<Whole>(turn), ring = static_cast<Whole>(far);
  const Float along = turn - Float(hue);
  return ::between(
    ::between(at(hue, ring), at(hue + 1, ring), along),
    ::between(at(hue, ring + 1), at(hue + 1, ring + 1), along),
    far - Float(ring));
}
