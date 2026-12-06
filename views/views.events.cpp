// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "views.events.hpp"

auto SOUND::VIEWS::evented(Whole stock, Whole at, const String &text)
  -> String {
  return COMMANDS::evented(stock, at, text);
}

auto SOUND::VIEWS::unevented(Whole stock, Whole at) -> Flag {
  return COMMANDS::unevented(stock, at);
}
