// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "piano.hands.hpp"
#include "piano.internal.hpp"

namespace {
constexpr STRING::Hot CHOSEN = "chosen {}";
}  // namespace

void SOUND::VIEWS::ROLL::HANDS::counted(SHELL::Session &session) {
  session.print(std::format(::CHOSEN, chosen(document()).size()));
}
