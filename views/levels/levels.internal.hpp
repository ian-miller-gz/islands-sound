// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "levels.hpp"

namespace SOUND::VIEWS::LEVELS {

void settle();

void hear();

void typed(GUI::Handle page, const String &id, const Address &address);

}  // namespace SOUND::VIEWS::LEVELS
