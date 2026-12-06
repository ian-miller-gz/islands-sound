// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::TRIAL {

void wear(GUI::Theme shade);
auto standing() -> Flag;
auto kept() -> GUI::Theme;
void restore();
void release();

}  // namespace SOUND::VIEWS::TRIAL
