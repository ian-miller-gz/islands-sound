// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../timeline.hpp"
#include "views.swatch.hpp"

namespace {

constexpr STRING::Hot DRESS = "trace";
constexpr STRING::Hot STRIPED = "stripe";

auto toned(STRING::Hot stem, Whole colour) -> String {
  namespace COLOUR = SOUND::ARRANGEMENT::TRACK::COLOUR;
  if (colour >= COLOUR::COUNT) return ::DRESS;
  return std::format(
    "{}{}{}", stem, colour / COLOUR::TONES, colour % COLOUR::TONES);
}

}  // namespace

auto SOUND::VIEWS::swatch(Whole colour) -> String {
  return ::toned(::DRESS, colour);
}

auto SOUND::VIEWS::stripe(Whole colour) -> String {
  return ::toned(::STRIPED, colour);
}
