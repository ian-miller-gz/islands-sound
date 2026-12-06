// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "commands.internal.hpp"

namespace SOUND::HISTORY::WORD {
constexpr STRING::Hot EVENT = "event";
}  // namespace SOUND::HISTORY::WORD

namespace SOUND::COMMANDS {

constexpr STRING::Hot ACTS[] = {
  "stop", "loop", "settings shade", "quiet", "wire", "unwire", "dial"};

auto read(const String &text) -> Whole;
auto known(const String &token) -> Flag;
auto unread(const String &text) -> String;
auto logic() -> Vector<SHELL::Command>;

namespace CHANGE {
auto evented(const Change &change) -> String;
auto evented(const Change &change, const String &value) -> Flag;
}  // namespace CHANGE

}  // namespace SOUND::COMMANDS
