// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS {

void file();
void exporting();

void settings();
void scan();
void presets();
void singing();
void recovery();
auto recovering() -> Flag;

void left();
auto leaving() -> Flag;

void taken();
auto asking() -> Flag;

}  // namespace SOUND::VIEWS
