// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "../control.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole BASE = 10;
constexpr Whole SAID = 3;
constexpr Whole CHANNELED = 4;
constexpr Whole DEVICED = 5;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, ::BASE);
}

}  // namespace

void SOUND::COMMANDS::strike(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::SAID)
    return session.print("strike <pitch> <force> [channel] [device]");
  tend();
  CONTROL::read(
    MIDI::Message{
      .kind = MIDI::Message::NOTE_ON,
      .channel = said.size() < ::CHANNELED ? 0 : ::counted(said[3]),
      .first = std::min(::counted(said[1]), CONTROL::LOUDEST),
      .second = std::min(::counted(said[2]), CONTROL::LOUDEST)},
    said.size() < ::DEVICED ? String() : said[4]);
  tend();
  session.print(reeled());
}
