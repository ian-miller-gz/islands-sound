// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.channel.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

auto reached(const String &root, Whole out) -> const Port * {
  if (!GRAPH::rooted(root)) return nullptr;
  const Vector<Port> &outs = GRAPH::held().nodes[GRAPH::at(root)].outs;
  return out < outs.size() ? &outs[out] : nullptr;
}

}  // namespace

auto SOUND::GRAPH::channel(const String &root, Whole out, Whole channel)
  -> Flag {
  if (::reached(root, out) == nullptr) return false;
  standing().nodes[at(root)].outs[out].channel = channel;
  PLAN::owe();
  return true;
}

auto SOUND::GRAPH::force(const String &root, Whole out, const Force &force)
  -> Flag {
  if (::reached(root, out) == nullptr) return false;
  standing().nodes[at(root)].outs[out].force = force;
  PLAN::owe();
  return true;
}

auto SOUND::GRAPH::GET::channel(const String &root, Whole out) -> Whole {
  const Port *port = ::reached(root, out);
  return port == nullptr ? NONE : port->channel;
}
