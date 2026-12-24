// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "commands.automate.hpp"

namespace {
using namespace SOUND;

auto aboard(const String &root) -> Vector<String> {
  const String clock = GRAPH::clock();
  Vector<String> names;
  for (const Node &node : GRAPH::held().nodes)
    if (node.seat == Node::PLUGIN && node.claim == root && node.name != clock)
      names.push_back(node.name);
  return names;
}

}  // namespace

auto SOUND::COMMANDS::AUTOMATE::devices(const String &root) -> Vector<String> {
  Vector<String> rest = ::aboard(root), found;
  for (const GRAPH::TRACE::Step &step : GRAPH::TRACE::trace(root)) {
    const auto at = std::ranges::find(rest, step.node);
    if (at == rest.end()) continue;
    found.push_back(step.node);
    rest.erase(at);
  }
  found.insert(found.end(), rest.begin(), rest.end());
  return found;
}
