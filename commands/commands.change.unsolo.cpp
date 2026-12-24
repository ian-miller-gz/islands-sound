// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.hush.hpp"
#include "commands.internal.hpp"

auto SOUND::COMMANDS::unsoloed() -> Flag {
  if (CHANGE::soloed({}).empty()) return false;
  return kept({.word = HISTORY::WORD::SOLO, .now = {}}, "unsolo");
}
