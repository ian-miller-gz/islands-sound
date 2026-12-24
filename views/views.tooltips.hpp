// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::TOOLTIPS {

using Reading = auto (*)(const String &key) -> String;

void lay(GUI::Handle page);

auto filled(const String &key) -> String;

auto filled(std::span<const STRING::Hot> keys) -> Vector<String>;

void note(GUI::Handle page, const String &id, const String &key);

void rows(GUI::Handle page);

void relay(GUI::Handle page);

}  // namespace SOUND::VIEWS::TOOLTIPS
