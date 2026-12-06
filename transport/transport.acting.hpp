// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "transport.hpp"

namespace SOUND::TRANSPORT {

auto acting() -> Flag;

namespace SET {

void acting(Flag door);

}  // namespace SET

}  // namespace SOUND::TRANSPORT
