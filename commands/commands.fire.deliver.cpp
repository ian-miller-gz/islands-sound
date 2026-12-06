// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../gates.hpp"
#include "../graph.hpp"
#include "../script.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;

struct Receiver {
  STRING::Hot plug;
  auto (*take)(const String &node, Whole in, const Event &event)
    -> Vector<COMMANDS::Sent>;
};

const Receiver RECEIVERS[] = {
  {SCRIPT::NAME, COMMANDS::executed}, {GATES::NAME, COMMANDS::gated}};

}  // namespace

auto SOUND::COMMANDS::deliver(const String &node, Whole in, const Event &event)
  -> Vector<Sent> {
  const Whole at = GRAPH::at(node);
  if (at == NONE) return {};
  const String plug = GRAPH::held().nodes[at].plugin;
  for (const Receiver &row : ::RECEIVERS)
    if (plug == row.plug) return row.take(node, in, event);
  return {};
}
