// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.menu.acts.hpp"
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

auto plugged() -> Vector<VIEWS::MENU::Act>;

namespace AUTOMATED {

auto offered(Whole row) -> Flag;
auto standing(Whole row) -> Flag;
void open(Whole row);

}  // namespace AUTOMATED

}  // namespace SOUND::VIEWS::RACK
