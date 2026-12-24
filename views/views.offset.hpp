// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::OFFSET {

void settled();

void keep(Float milliseconds);

auto kept() -> Float;

void stood(GUI::Handle page);
void turned(GUI::Handle page);

void measured();

}  // namespace SOUND::VIEWS::OFFSET
