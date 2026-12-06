// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "../views.hpp"

void SOUND::COMMANDS::pointer(SHELL::Session &session) {
  session.print(std::format("pointer {}", VIEWS::pointing()));
}
