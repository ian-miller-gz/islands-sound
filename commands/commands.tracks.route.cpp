// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "commands.tracks.hpp"

namespace {
using namespace SOUND;

constexpr Float WEST = 10.0f;
constexpr Float NORTH = 60.0f;
constexpr Float STEP = 210.0f;
constexpr Float SOUTH = 200.0f;

auto first(const String &root, const Vector<Port> Node::*side) -> Whole {
  const Vector<Port> &ports = GRAPH::held().nodes[GRAPH::at(root)].*side;
  for (Whole port = 0; port < ports.size(); ++port)
    if (ports[port].kind == KIND::AUDIO) return port;
  return NONE;
}

}  // namespace

void SOUND::COMMANDS::route(const String &root) {
  const String master = GRAPH::claimed(GRAPH::clock());
  if (master.empty() || master == root || !GRAPH::rooted(root)) return;
  const Whole out = ::first(root, &Node::outs);
  const Whole in = ::first(master, &Node::ins);
  if (out == NONE || in == NONE) return;
  if (GRAPH::hookup(root, out, master, in)) laid(root, master);
}

void SOUND::COMMANDS::laid(const String &root, const String &master) {
  GRAPH::home(root, ::WEST, ::NORTH);
  GRAPH::home(master, root, ::WEST + ::STEP, ::NORTH);
  GRAPH::home(GRAPH::recorder(root), ::WEST, ::NORTH + ::SOUTH);
}
