// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "signals.internal.hpp"

namespace SOUND::VIEWS::SIGNALS::EVENTS {
constexpr STRING::Hot STRIP = "signals.events";
constexpr STRING::Hot MARK = "signals.event";
struct Mark {
  Whole stock = NONE, local = 0, at = 0, until = 0, kind = 0;
  String text;
  auto operator==(const Mark &) const -> bool = default;
};
auto gathered() -> Vector<Mark>;
void compose(GUI::Handle page);
void forget();
void hands(GUI::Handle page, Flag open);
void run(GUI::Handle page);
void state(SHELL::Session &session);
void shed();
}  // namespace SOUND::VIEWS::SIGNALS::EVENTS
