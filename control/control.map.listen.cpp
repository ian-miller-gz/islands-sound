// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.map.hpp"

namespace {
using namespace SOUND;

Address listen;

}  // namespace

void SOUND::CONTROL::MAP::arm(const Address &address) { ::listen = address; }

void SOUND::CONTROL::MAP::cancel() { ::listen = {}; }

auto SOUND::CONTROL::MAP::listening() -> Address { return ::listen; }
