// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "views.attention.hpp"

auto SOUND::VIEWS::ATTENTION::aimed() -> String { return aimed(viewed()); }

void SOUND::VIEWS::ATTENTION::aim(Slot &slot, const String &node) {
  slot.node = node;
  if (&slot == &get(shown())) CONTROL::aim(node);
}

void SOUND::VIEWS::ATTENTION::aim(const String &node) { aim(viewed(), node); }
