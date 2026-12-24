// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void opened(GUI::Handle page);

auto opened(GUI::Handle page, Whole row) -> Flag;

namespace BOX {

auto labels(Whole row, Float across, TOOLTIPS::Reading said) -> Vector<String>;

void take(Whole row, Whole taken);

auto audible(Whole row) -> Flag;

void why(Whole row);
auto singable(Whole row) -> Flag;
void sing(Whole row);

}  // namespace BOX

}  // namespace SOUND::VIEWS::ARRANGEMENT
