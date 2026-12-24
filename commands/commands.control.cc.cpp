// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../control.hpp"
#include "commands.control.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot USAGE = "cc <number> <value>";

}  // namespace

void SOUND::COMMANDS::cc(SHELL::Session &session) {
  if (session.arguments.size() < 3) return session.print(::USAGE);
  if (!numbered(session, 1, 2)) return;
  tend();
  CONTROL::read(
    MIDI::Message{
      .kind = MIDI::Message::CONTROL,
      .channel = 0,
      .first = std::min(counted(session.arguments[1]), CONTROL::LOUDEST),
      .second = std::min(counted(session.arguments[2]), CONTROL::LOUDEST)});
  tend();
  session.print(reeled());
}
