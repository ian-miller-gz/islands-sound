// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.map.hpp"

namespace SOUND::CONTROL::MAP {

void pick(const Address &address, Flag on);
auto caught(const Address &address, Float turned, Float present, Float step)
  -> Flag;
auto waiting(const Address &address, Float present, Float step) -> Flag;

}  // namespace SOUND::CONTROL::MAP
