// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "commands.quiet.hpp"

namespace {
using namespace SOUND;

struct Prior {
  String node;
  Flag quiet = false;
};

Vector<Prior> priors;

auto logged(const String &node) -> Flag {
  return std::ranges::find(::priors, node, &Prior::node) != ::priors.end();
}

}  // namespace

auto SOUND::COMMANDS::QUIET::act(const String &node, Flag on) -> Flag {
  const Flag was = GRAPH::quieted(node);
  if (!GRAPH::quiet(node, on)) return false;
  if (!::logged(node)) ::priors.push_back({node, was});
  return true;
}

void SOUND::COMMANDS::QUIET::restore() {
  for (const Prior &prior : ::priors) GRAPH::quiet(prior.node, prior.quiet);
  ::priors.clear();
}

void SOUND::COMMANDS::QUIET::forget(const String &node) {
  std::erase_if(
    ::priors, [&](const Prior &prior) { return prior.node == node; });
}

void SOUND::COMMANDS::QUIET::forget() { ::priors.clear(); }
