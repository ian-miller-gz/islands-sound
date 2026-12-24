// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../control.hpp"
#include "commands.control.hpp"

namespace {
using namespace SOUND;

constexpr Whole SAID = 3;
constexpr Whole CHANNELED = 4;
constexpr Whole DEVICED = 5;

}  // namespace

void SOUND::COMMANDS::strike(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::SAID)
    return session.print("strike <pitch> <force> [channel] [device]");
  if (!numbered(session, 1, 3)) return;
  tend();
  CONTROL::read(
    MIDI::Message{
      .kind = MIDI::Message::NOTE_ON,
      .channel = said.size() < ::CHANNELED ? 0 : counted(said[3]),
      .first = std::min(counted(said[1]), CONTROL::LOUDEST),
      .second = std::min(counted(said[2]), CONTROL::LOUDEST)},
    said.size() < ::DEVICED ? String() : said[4]);
  tend();
  session.print(reeled());
}
