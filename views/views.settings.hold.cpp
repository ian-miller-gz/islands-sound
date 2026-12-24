// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.settings.colours.hpp"

namespace {
using namespace SOUND;
namespace COLOURS = VIEWS::COLOURS;

DRESS::Pick picks[std::size(COLOURS::MAINS)];

}  // namespace

auto SOUND::VIEWS::COLOURS::PICKERS::held(DRESS::Main which) -> DRESS::Pick & {
  return ::picks[static_cast<Whole>(which)];
}

auto SOUND::VIEWS::COLOURS::PICKERS::colored(DRESS::Main which) -> GFX::Color {
  DRESS::Choice choice = worn();
  return DRESS::main(choice, which);
}

void SOUND::VIEWS::COLOURS::PICKERS::read(DRESS::Main which) {
  const GUI::Theme shade = GUI::GET::theme();
  if (DRESS::mixed(shade, which, held(which)) != colored(which))
    held(which) = DRESS::picked(shade, which, colored(which));
}

void SOUND::VIEWS::COLOURS::PICKERS::wear(
  DRESS::Main which, const GFX::Color &color) {
  DRESS::Choice choice = worn();
  DRESS::main(choice, which) = color;
  if (which == DRESS::Main::HIGHLIGHT) choice.paired = true;
  COLOURS::wear(choice);
}

void SOUND::VIEWS::COLOURS::PICKERS::turned(DRESS::Main which) {
  wear(which, DRESS::mixed(GUI::GET::theme(), which, held(which)));
}
