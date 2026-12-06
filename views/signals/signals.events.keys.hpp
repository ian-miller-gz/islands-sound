// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "signals.events.hpp"

namespace SOUND::VIEWS::SIGNALS::EVENTS {

void seat(GUI::Handle page, Float x, const Mark &mark);
void keyed(GUI::Handle page, Flag open);

}  // namespace SOUND::VIEWS::SIGNALS::EVENTS
