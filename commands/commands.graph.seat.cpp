// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../graph.hpp"
#include "../history.hpp"
#include "../kind.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../commands.hpp"
#include "commands.graph.wire.hpp"

namespace {
using namespace SOUND;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, 10);
}

auto rests(const String &plugin) -> STRING::Hot {
  return KIND::GET::rest(KIND::meant(GRAPH::typed(plugin)));
}

}  // namespace

void SOUND::COMMANDS::seat(SHELL::Session &session) {
  if (session.arguments.size() < 2)
    return session.print("seat <plugin> [track]");
  String root;
  if (session.arguments.size() > 2) {
    const Whole track = ::counted(session.arguments[2]);
    if (track >= TIMELINE::held().tracks.size())
      return session.print("seat refused: no such track");
    root = TIMELINE::held().tracks[track].root;
    if (!GRAPH::rooted(root))
      return session.print("seat refused: track lacks root");
  }
  const STRING::Hot rest = ::rests(session.arguments[1]);
  if (rest[0] != '\0')
    return session.print(std::format("seat refused: {}", rest));
  if (GRAPH::bound(session.arguments[1]))
    return session.print("seat refused: surface plugin");
  const String node = GRAPH::seat(session.arguments[1]);
  if (node.empty()) return session.print("no such plugin");
  SESSION::seated(session.arguments[1]);
  GRAPH::claim(node, root);
  HISTORY::record({.act = "seat", .graph = covered(node)});
  session.print(seated(node));
}
