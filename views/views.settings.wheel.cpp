// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include <island/graphics/sprites/sprites.hpp>

#include "views.settings.wheel.hpp"

namespace {
using namespace SOUND;
namespace PICKERS = VIEWS::COLOURS::PICKERS;

constexpr STRING::Hot BOUND = "wheels.{}.{}";
constexpr STRING::Hot WHEEL = "wheel";
constexpr Whole SIDE = 240, LIGHTS = 8, CELLS = LIGHTS + 2;
constexpr Float STEPS = 255.0f, WHOLE = 1.0f, HALF = 0.5f;

Flag baked[2][CELLS] = {};

auto lit(Whole cell) -> Float { return Float(cell) / Float(::LIGHTS - 1); }

auto kind(Whole cell) -> DRESS::Main {
  if (cell < ::LIGHTS) return DRESS::Main::GROUND;
  return cell == ::LIGHTS ? DRESS::Main::ACCENT : DRESS::Main::HIGHLIGHT;
}

auto covered(DRESS::Main which, const PICKERS::Spot &spot) -> Float {
  const Float texel = 2.0f / Float(::SIDE);
  const Float far = std::hypot(spot.x, spot.y);
  const Float out = std::clamp((::WHOLE - far) / texel, 0.0f, ::WHOLE);
  if (which == DRESS::Main::GROUND) return out;
  return std::min(
    out, std::clamp((far - PICKERS::HOLE) / texel, 0.0f, ::WHOLE));
}

void painted(
  Vector<Byte> &sheet, const PICKERS::Table &table, DRESS::Main which,
  Whole at) {
  const auto across = [](Whole texel) {
    return (Float(texel) + ::HALF) * 2.0f / Float(::SIDE) - ::WHOLE;
  };
  const PICKERS::Spot spot = {across(at % ::SIDE), across(at / ::SIDE)};
  const Float cover = ::covered(which, spot);
  if (cover <= 0.0f) return;
  const GFX::Color color = table.read(PICKERS::pick(which, spot, 0.0f));
  const Float bytes[] = {color.r, color.g, color.b, cover};
  for (Whole channel = 0; channel < std::size(bytes); ++channel)
    sheet[at * std::size(bytes) + channel] =
      static_cast<Byte>(std::round(bytes[channel] * ::STEPS));
}

auto bound(GUI::Theme shade, Whole cell) -> String {
  const String name = std::format(::BOUND, Whole(shade), cell);
  if (::baked[shade][cell]) return name;
  const DRESS::Main which = ::kind(cell);
  const PICKERS::Table table(shade, which, ::lit(cell));
  Vector<Byte> sheet(::SIDE * ::SIDE * GFX::TEXTURES::STRIDE);
  for (Whole at = 0; at < ::SIDE * ::SIDE; ++at)
    ::painted(sheet, table, which, at);
  GUI::bind(
    name.c_str(),
    GFX::SPRITES::ATLASES::create(::SIDE, ::SIDE, {::SIDE, ::SIDE}, sheet));
  ::baked[shade][cell] = true;
  return name;
}

}  // namespace

void SOUND::VIEWS::COLOURS::PICKERS::drawn(
  GUI::Handle page, DRESS::Main which, Float light) {
  Whole cell = which == DRESS::Main::ACCENT ? ::LIGHTS : ::LIGHTS + 1;
  if (which == DRESS::Main::GROUND)
    cell = static_cast<Whole>(std::round(light * Float(::LIGHTS - 1)));
  const String name = ::bound(GUI::GET::theme(), cell);
  GUI::set(page, named(which, ::WHEEL).c_str(), GUI::Image{name});
}
