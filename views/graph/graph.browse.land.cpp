// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "graph.browse.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "import";
constexpr STRING::Hot HELP = "lands WAVE, MIDI";
constexpr STRING::Hot USAGE = "import <path>";

void load(SHELL::Session &session) {
  if (session.arguments.size() < 2) return session.print(::USAGE);
  session.print(VIEWS::WIRED::BROWSE::land(session.arguments[1]).line);
}

}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::land(const String &path) -> COMMANDS::Answer {
  return COMMANDS::imported({path}, {.track = steered()});
}

auto SOUND::VIEWS::WIRED::BROWSE::words() -> Vector<SHELL::Command> {
  return {{::NAME, ::HELP, ::load}};
}
