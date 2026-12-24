// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../score.hpp"
#include "commands.answer.hpp"

namespace SOUND::COMMANDS {

struct Land {
  Whole track = NONE, lane = NONE, at = NONE;
};

auto imported(const Vector<String> &paths, Land seat) -> Answer;

}  // namespace SOUND::COMMANDS
