// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::FILES::NAMING {

void raise(GUI::Handle page, const String &path);
void lower();
auto stands() -> Flag;

void pick(GUI::Handle page);

auto take(GUI::Handle page) -> String;

void frame(GUI::Handle page);

}  // namespace SOUND::VIEWS::FILES::NAMING
