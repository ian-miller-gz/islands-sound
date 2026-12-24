// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "dress.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr Whole COUNT = 6;

struct Recipe {
  STRING::Hot name = "", ground = "", accent = "", highlight = "";
};

constexpr Recipe LIGHTS[COUNT] = {
  {"sand"},
  {"chalk", "f5f6f8", "2f74d0"},
  {"sage", "eef5ea", "23875a", "f3cf74"},
  {"rose", "fbeef0", "cf3f74"},
  {"sky", "eaf4fc", "dc6032", "9fcdf5"},
  {"lilac", "f4effc", "7d55cc", "f5c88a"}};

constexpr Recipe DARKS[COUNT] = {
  {"cocoa"},
  {"graphite", "1b1c1f", "6ba6f2"},
  {"midnight", "0f1a30", "f0b04a", "24498a"},
  {"forest", "12211a", "58c98d"},
  {"plum", "231529", "f07ab8", "563a92"},
  {"black", "000000", "fa934e"}};

auto mixed(GUI::Theme shade, const Recipe &recipe) -> Choice {
  Choice choice = resting(shade);
  read(recipe.ground, choice.ground);
  read(recipe.accent, choice.accent);
  choice.paired = read(recipe.highlight, choice.highlight);
  return settled(shade, choice);
}

auto made(GUI::Theme shade) -> std::array<Ready, COUNT> {
  const Recipe *recipes = shade == GUI::DARK ? DARKS : LIGHTS;
  std::array<Ready, COUNT> ready;
  for (Whole at = 0; at < COUNT; ++at)
    ready[at] = {recipes[at].name, ::mixed(shade, recipes[at])};
  return ready;
}

}  // namespace

auto SOUND::DRESS::ready(GUI::Theme shade) -> std::span<const Ready> {
  static const std::array<Ready, COUNT> themes[] = {
    ::made(GUI::LIGHT), ::made(GUI::DARK)};
  return themes[shade];
}
