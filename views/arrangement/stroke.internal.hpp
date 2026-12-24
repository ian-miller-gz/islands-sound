// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>
#include <island/gui/stroke.hpp>

#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

struct Draft {
  Whole track = NONE, lane = 0, band = 0, kind = 0, at = 0, frames = 0;
};
auto drafting() -> Draft;

void ghost();

void draft();

auto drawing(const GUI::SAC::STROKE::Gesture &gesture) -> Flag;

void drawn(Flag pencil);

auto carrying() -> Whole;

auto stroke() -> GUI::SAC::STROKE::Gesture;

auto abandoned() -> Flag;
void easel();
void easel(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ARRANGEMENT
