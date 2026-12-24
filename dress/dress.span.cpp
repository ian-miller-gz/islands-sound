// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dress.span.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr Range RANGES[] = {
  {.least = 0.945f,
   .most = 0.975f,
   .tint = 0.045f,
   .faint = 0.07f,
   .full = 0.18f},
  {.least = 0.0f, .most = 0.26f, .tint = 0.05f, .faint = 0.07f, .full = 0.17f}};

}  // namespace

auto SOUND::DRESS::range(GUI::Theme shade) -> const Range & {
  return ::RANGES[shade];
}

auto SOUND::DRESS::main(Choice &choice, Main which) -> GFX::Color & {
  if (which == Main::GROUND) return choice.ground;
  return which == Main::ACCENT ? choice.accent : choice.highlight;
}

auto SOUND::DRESS::span(GUI::Theme shade, Main which) -> Span {
  const Range &kept = range(shade);
  if (which == Main::GROUND) return {0.0f, kept.tint};
  if (which == Main::ACCENT) return {kept.faint, kept.full};
  const Float share = COLOUR::polar(resting(shade).highlight).chroma /
                      COLOUR::polar(resting(shade).accent).chroma;
  return {kept.faint * share, kept.full * share};
}

auto SOUND::DRESS::keyed(GUI::Theme shade, Main which) -> Float {
  Choice was = resting(shade);
  return COLOUR::luminance(main(was, which));
}
