// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

#include "commands.answer.hpp"

namespace SOUND::COMMANDS::SONG {

auto named(const String &path) -> Flag;

auto imported(const String &path, Whole at = NONE) -> Answer;

auto founded(const String &path) -> Answer;

auto refusal(const String &path) -> STRING::Hot;

auto exported(const String &path) -> Answer;

}  // namespace SOUND::COMMANDS::SONG
