// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::PRESETS {

constexpr STRING::Hot ROWS = "preset.rows";
constexpr STRING::Hot NAME = "preset.name";
constexpr STRING::Hot NOTE = "preset.note";

void raise(const String &node);
auto raised() -> Flag;

void listed(GUI::Handle page, const String &node, const String &note);
auto names() -> const Vector<String> &;
void kept(GUI::Handle page, const String &node);
void taken(GUI::Handle page, const String &node, const String &name);
void shed(GUI::Handle page, const String &node, const String &name);

}  // namespace SOUND::VIEWS::PRESETS
