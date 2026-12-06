// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::COMMANDS {

void script(SHELL::Session &session);
void scripts(SHELL::Session &session);
auto scripted(const String &node, const String &text) -> Flag;

struct Ran {
  Whole count = 0;
  String line, answer;
  Flag refused = false;
};

}  // namespace SOUND::COMMANDS

namespace SOUND::COMMANDS::RUNS {

auto get(const String &node) -> Ran;
void sweep();
void forget();

}  // namespace SOUND::COMMANDS::RUNS

namespace SOUND::COMMANDS {

struct Held {
  Flag a = false, b = false, open = false;
};

}  // namespace SOUND::COMMANDS

namespace SOUND::COMMANDS::GATED {

constexpr STRING::Hot STATES[] = {"shut", "open"};

auto get(const String &node) -> Held;
auto op(const String &node) -> Whole;
auto judge(Whole op, Flag a, Flag b) -> Flag;
void sweep();
void forget();

}  // namespace SOUND::COMMANDS::GATED
