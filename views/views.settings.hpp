// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "views.keys.hpp"

namespace SOUND::VIEWS::SETTINGS {

constexpr Whole SUMMON = ',';

constexpr Chord SUMMONED = {.code = SUMMON, .control = true};

void raise();

}  // namespace SOUND::VIEWS::SETTINGS

namespace SOUND::VIEWS::KEPT {

constexpr STRING::Hot PATH = "configs/sound.yaml";

auto get(STRING::Hot path, const String &key) -> String;

auto get(const String &key) -> String;

void put(const String &key, const String &value);

}  // namespace SOUND::VIEWS::KEPT

namespace SOUND::VIEWS::TABS {

constexpr Whole THEME = 0;

void paged(GUI::Handle page, Whole tab);

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::TABS

namespace SOUND::VIEWS::DEVELOPED {

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::DEVELOPED

namespace SOUND::VIEWS::AUDIO {

void settled();

void stood(GUI::Handle page);

void turned(GUI::Handle page);

namespace DEVICES {

void settled();

void turned(GUI::Handle page);

}  // namespace DEVICES

}  // namespace SOUND::VIEWS::AUDIO

namespace SOUND::VIEWS::STORAGE {

void settled();

void stood(GUI::Handle page);

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::STORAGE
