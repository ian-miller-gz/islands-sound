// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "commands.group.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole NODE = 1, VALUE = 2;

}  // namespace

void SOUND::COMMANDS::group(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::NODE) return session.print("group <node> [none|1-16]");
  const String &node = said[::NODE];
  const Change change = {.word = HISTORY::WORD::GROUP, .at = node};
  if (stated(change).empty())
    return session.print(std::format("group refused: {}", node));
  if (said.size() > ::VALUE && !grouped(node, said[::VALUE]))
    return session.print(std::format("group refused: {}", said[::VALUE]));
  session.print(std::format("group {} {}", node, stated(change)));
}
