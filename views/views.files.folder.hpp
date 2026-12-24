// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::FILES::FOLDER {

void raise(GUI::Handle page, const String &path);
void lower();
auto stands() -> Flag;

auto take(GUI::Handle page) -> String;

}  // namespace SOUND::VIEWS::FILES::FOLDER
