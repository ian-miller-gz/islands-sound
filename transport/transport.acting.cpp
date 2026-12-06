// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transport.acting.hpp"

namespace {

Flag door = false;

}  // namespace

auto SOUND::TRANSPORT::acting() -> Flag { return ::door && marker().playing; }

void SOUND::TRANSPORT::SET::acting(Flag door) { ::door = door; }
