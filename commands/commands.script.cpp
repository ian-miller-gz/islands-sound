// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../script.hpp"
#include "commands.script.hpp"

namespace {
using namespace SOUND;

constexpr Whole TEXT = 2;
constexpr STRING::Hot GAP = " ";

auto joined(const Vector<String> &parts, STRING::Hot between) -> String {
  String text;
  for (const String &part : parts)
    text += (text.empty() ? String() : between) + part;
  return text;
}

auto shown(const String &node) -> String {
  return std::format(
    "script {} {}", node, ::joined(SCRIPT::lines(node), SCRIPT::LINE));
}

}  // namespace

void SOUND::COMMANDS::script(SHELL::Session &session) {
  const Vector<String> &arguments = session.arguments;
  if (arguments.size() < TEXT)
    return session.print("script <node> [<line ...>]");
  const String &node = arguments[1];
  if (GRAPH::at(node) == NONE)
    return session.print("script refused: no such node");
  if (!SCRIPT::executor(node))
    return session.print("script refused: executor only");
  const Vector<String> said(arguments.begin() + TEXT, arguments.end());
  const STRING::Hot rest =
    KIND::GET::rest(KIND::meant(GRAPH::typed(SCRIPT::NAME)));
  if (!said.empty() && rest[0] != '\0')
    return session.print(std::format("script refused: {}", rest));
  if (!said.empty()) scripted(node, ::joined(said, GAP));
  session.print(::shown(node));
}

void SOUND::COMMANDS::scripts(SHELL::Session &session) {
  for (const Node &node : GRAPH::held().nodes)
    if (SCRIPT::executor(node.name)) session.print(::shown(node.name));
}
