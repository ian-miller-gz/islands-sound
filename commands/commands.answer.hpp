// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::COMMANDS {

struct Answer {
  String line;
  String notice;
  Flag done = true;
};

}  // namespace SOUND::COMMANDS
