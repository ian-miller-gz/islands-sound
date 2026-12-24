// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "dress.span.hpp"

namespace {
using namespace SOUND::DRESS;

auto lit(GUI::Theme shade, Float share) -> Float {
  const Range &kept = range(shade);
  return kept.least + (kept.most - kept.least) * share;
}

auto shown(GUI::Theme shade, Main which, Float light, Float chroma, Float hue)
  -> GFX::Color {
  if (which != Main::GROUND)
    return COLOUR::toned(keyed(shade, which), chroma, hue);
  return COLOUR::color({::lit(shade, light), chroma, hue});
}

auto reach(GUI::Theme shade, Main which, Float light, Float hue) -> Float {
  const Float most = span(shade, which).most;
  const GFX::Color full = ::shown(shade, which, light, most, hue);
  return std::clamp(COLOUR::polar(full).chroma, span(shade, which).least, most);
}

}  // namespace

auto SOUND::DRESS::mixed(GUI::Theme shade, Main which, const Pick &pick)
  -> GFX::Color {
  const Float least = span(shade, which).least;
  const Float most = ::reach(shade, which, pick.light, pick.hue);
  return ::shown(
    shade, which, pick.light, least + (most - least) * pick.full, pick.hue);
}

auto SOUND::DRESS::picked(GUI::Theme shade, Main which, const GFX::Color &color)
  -> Pick {
  const Range &kept = range(shade);
  const COLOUR::Polar polar = COLOUR::polar(color);
  const Float light = std::clamp(
    (polar.light - kept.least) / (kept.most - kept.least), 0.0f, 1.0f);
  const Float least = span(shade, which).least;
  const Float room = ::reach(shade, which, light, polar.hue) - least;
  const Float full = room > 0.0f ? (polar.chroma - least) / room : 0.0f;
  return {polar.hue, std::clamp(full, 0.0f, 1.0f), light};
}
