// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::COMMANDS {

struct Hook {
  void (*play)() = nullptr;
  void (*stop)() = nullptr;
};

void watch(Flag playing);

}  // namespace SOUND::COMMANDS
