// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::DECK {

void tempo(GUI::Handle page);

void read(GUI::Handle page);
auto timed() -> Flag;

void click(GUI::Handle page);

void fit(GUI::Handle page);

void play();
void halt();
void toggle();
void home();
void arm();
void loop();

void keys();

}  // namespace SOUND::VIEWS::DECK
