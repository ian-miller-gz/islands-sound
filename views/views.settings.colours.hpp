// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "../dress.hpp"

namespace SOUND::VIEWS::COLOURS {

constexpr DRESS::Main MAINS[] = {
  DRESS::Main::GROUND, DRESS::Main::ACCENT, DRESS::Main::HIGHLIGHT};

auto worn() -> const DRESS::Choice &;

void wear(const DRESS::Choice &choice);

void keep();

void settled();

auto told() -> String;

void stood(GUI::Handle page);

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::COLOURS

namespace SOUND::VIEWS::COLOURS::PICKERS {

struct Spot {
  Float x = 0.0f, y = 0.0f;
};

constexpr Float HOLE = 0.5f;

auto spot(DRESS::Main which, const DRESS::Pick &pick) -> Spot;

auto pick(DRESS::Main which, const Spot &spot, Float light) -> DRESS::Pick;

auto named(DRESS::Main which, STRING::Hot part) -> String;

void drawn(GUI::Handle page, DRESS::Main which, Float light);

auto held(DRESS::Main which) -> DRESS::Pick &;

auto colored(DRESS::Main which) -> GFX::Color;

void read(DRESS::Main which);

void wear(DRESS::Main which, const GFX::Color &color);

void turned(DRESS::Main which);

void stood(GUI::Handle page);

auto turned(GUI::Handle page) -> Flag;

}  // namespace SOUND::VIEWS::COLOURS::PICKERS

namespace SOUND::VIEWS::COLOURS::READY {

void stood(GUI::Handle page);

auto turned(GUI::Handle page) -> Flag;

}  // namespace SOUND::VIEWS::COLOURS::READY
