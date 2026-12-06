// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.destinations.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "cable {} {} {} {}";
constexpr STRING::Hot LABELLED = "{} {}";
constexpr STRING::Hot PLAIN = "plain";

}  // namespace

void SOUND::COMMANDS::cables(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::document();
  for (const VIEWS::WIRED::Cable &cable : VIEWS::WIRED::GET::cables(page)) {
    const String dress = cable.style.empty() ? String(::PLAIN) : cable.style;
    const String line =
      std::format(::LINE, cable.out, cable.node, cable.in, dress);
    session.print(
      cable.label.empty() ? line : std::format(::LABELLED, line, cable.label));
  }
}
