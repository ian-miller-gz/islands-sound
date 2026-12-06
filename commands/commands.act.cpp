// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../transport.hpp"
#include "commands.act.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot USAGE = "act <command ...>";
constexpr STRING::Hot REFUSED = "act refused: {}";
constexpr Char GAP = ' ';

auto split(const String &line) -> Vector<String> {
  Vector<String> parts = STRING::split(line, ::GAP);
  std::erase(parts, String());
  return parts;
}

auto found(const String &head) -> const SHELL::Command * {
  if (head == COMMANDS::ACT) return nullptr;
  const Vector<SHELL::Command> &rows = COMMANDS::table();
  const auto row = std::ranges::find_if(
    rows, [&](const SHELL::Command &command) { return head == command.name; });
  return row == rows.end() ? nullptr : &*row;
}

auto joined(const Vector<String> &arguments) -> String {
  String line;
  for (Whole at = 1; at < arguments.size(); ++at)
    line += (line.empty() ? String() : String(1, ::GAP)) + arguments[at];
  return line;
}

}  // namespace

auto SOUND::COMMANDS::act(const String &line) -> Vector<String> {
  const Vector<String> parts = ::split(line);
  if (parts.empty()) return {String(::USAGE)};
  const SHELL::Command *row = ::found(parts.front());
  if (row == nullptr) return {std::format(::REFUSED, parts.front())};
  Gathered session;
  session.arguments = parts;
  TRANSPORT::SET::acting(true);
  row->action(session);
  TRANSPORT::SET::acting(false);
  return session.lines;
}

void SOUND::COMMANDS::act(SHELL::Session &session) {
  for (const String &line : act(::joined(session.arguments)))
    session.print(line);
}
