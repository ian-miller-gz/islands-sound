// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../graph.hpp"
#include "../script.hpp"
#include "commands.act.hpp"
#include "commands.events.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ARGUMENT = "$1";
constexpr STRING::Hot REFUSED = "act refused: {}";
constexpr STRING::Hot REFUSAL = "{} refused";
constexpr STRING::Hot RAISED[] = {"true", "on"};
constexpr STRING::Hot FLAGS[] = {"off", "on"};
constexpr Char GAP = ' ';

Map<String, COMMANDS::Ran> runs;

auto spelled(const Event &event) -> String {
  if (event.kind != EVENT::TRUTH) return event.text;
  const Flag raised =
    std::ranges::find(::RAISED, event.text) != std::end(::RAISED);
  return ::FLAGS[raised];
}

auto bound(String line, const String &value) -> String {
  const String argument(::ARGUMENT);
  for (Whole at = line.find(argument); at != String::npos;
       at = line.find(argument, at + value.size()))
    line.replace(at, argument.size(), value);
  return line;
}

auto answered(const String &line) -> COMMANDS::Ran {
  const String command = line.substr(0, line.find(::GAP));
  if (COMMANDS::read(line) != EVENT::ACT)
    return {
      .line = line, .answer = std::format(::REFUSED, command), .refused = true};
  const Vector<String> said = COMMANDS::act(line);
  const String answer = said.empty() ? String() : said.front();
  return {
    .line = line,
    .answer = answer,
    .refused = answer.starts_with(std::format(::REFUSAL, command))};
}

void run(const String &node, const String &line) {
  COMMANDS::Ran ran = ::answered(line);
  ran.count = COMMANDS::RUNS::get(node).count + 1;
  ::runs[node] = ran;
}

}  // namespace

auto SOUND::COMMANDS::executed(const String &node, Whole, const Event &event)
  -> Vector<Sent> {
  const Flag act = event.kind == EVENT::ACT;
  for (const String &line :
       act ? Vector<String>{event.text} : SCRIPT::lines(node))
    ::run(node, act ? line : ::bound(line, ::spelled(event)));
  return {};
}

void SOUND::COMMANDS::executed(SHELL::Session &session) {
  for (const Node &node : GRAPH::held().nodes) {
    if (!SCRIPT::executor(node.name)) continue;
    const Ran ran = RUNS::get(node.name);
    const String line =
      ran.line.empty() ? String() : String(1, ::GAP) + ran.line;
    session.print(std::format("executed {} {}{}", node.name, ran.count, line));
    if (ran.refused)
      session.print(std::format("refused {} {}", node.name, ran.answer));
  }
}

auto SOUND::COMMANDS::RUNS::get(const String &node) -> Ran {
  const auto found = ::runs.find(node);
  return found == ::runs.end() ? Ran{} : found->second;
}

void SOUND::COMMANDS::RUNS::sweep() {
  std::erase_if(
    ::runs, [](const auto &entry) { return !SCRIPT::executor(entry.first); });
}

void SOUND::COMMANDS::RUNS::forget() { ::runs.clear(); }
