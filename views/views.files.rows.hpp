// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.disk.hpp"
#include "views.hpp"

namespace SOUND::VIEWS::FILES::ROWS {

auto enter(GUI::Handle page, const String &folder) -> Flag;

void bare(Flag on);

auto folder(Whole row) -> String;

auto shown() -> const String &;

void up(GUI::Handle page);

void frame(GUI::Handle page);

auto take(GUI::Handle page) -> String;

}  // namespace SOUND::VIEWS::FILES::ROWS
