// SPDX-License-Identifier: AGPL-3.0-or-later
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;
using DIAGNOSIS::Spot;

constexpr STRING::Hot CIRCLED = "why.cable.circled";
constexpr STRING::Hot LOOSE = "why.cable.loose";

auto wanted(const Spot &spot) -> Wire {
  const Node &node = DIAGNOSIS::held(spot.node);
  const Whole out =
    spot.out == NONE ? DIAGNOSIS::first(node.outs, KIND::AUDIO) : spot.out;
  const String clock = GRAPH::clock(), master = GRAPH::claimed(clock);
  if (node.name == master) return {node.name, out, clock, 0};
  const Whole home = GRAPH::at(node.claim);
  if (node.seat != Node::PLUGIN || home == NONE)
    return {node.name, out, master, 0};
  const Node &root = DIAGNOSIS::held(home);
  for (Whole in = 0; in < root.ins.size(); ++in) {
    const Port &port = root.ins[in];
    if (port.kind != KIND::AUDIO || port.lane == NONE) continue;
    if (DIAGNOSIS::among(
          DIAGNOSIS::reached({home, port.lane}), GRAPH::at(clock)))
      return {node.name, out, root.name, in};
  }
  return {node.name, out, master, 0};
}

auto circled(const Vector<Spot> &came) -> Cause {
  for (const Wire &wire : GRAPH::held().wires) {
    const Whole from = GRAPH::at(wire.from), to = GRAPH::at(wire.to);
    if (from == NONE || to == NONE || !GRAPH::dormant(wire)) continue;
    if (!DIAGNOSIS::among(came, from)) continue;
    const Node &node = DIAGNOSIS::held(from), &next = DIAGNOSIS::held(to);
    return {
      .key = ::CIRCLED,
      .said = {DIAGNOSIS::named(node), DIAGNOSIS::named(next)},
      .place = DIAGNOSIS::DEVICE,
      .at = {.track = DIAGNOSIS::entered(node.claim), .node = node.name}};
  }
  return {};
}

auto audible(const Spot &spot) -> Flag {
  const Node &node = DIAGNOSIS::held(spot.node);
  return spot.out == NONE ? DIAGNOSIS::gives(node)
                          : node.outs[spot.out].kind == KIND::AUDIO;
}

}  // namespace

auto SOUND::DIAGNOSIS::first(const Vector<Port> &ports, Whole kind) -> Whole {
  for (Whole port = 0; port < ports.size(); ++port)
    if (ports[port].kind == kind) return port;
  return NONE;
}

auto SOUND::DIAGNOSIS::joining(Cause cause, const Wire &wire) -> Cause {
  cause.wire = wire;
  if (wire.out == NONE || wire.in == NONE) return cause;
  const STRING::Hot refused =
    GRAPH::refusal(wire.from, wire.out, wire.to, wire.in);
  if (*refused == '\0') cause.repair = CONNECT;
  return cause;
}

auto SOUND::DIAGNOSIS::uncabled(const Vector<Spot> &came) -> Cause {
  if (const Cause cause = ::circled(came); *cause.key != '\0') return cause;
  const Spot *last = nullptr;
  for (const Spot &spot : came)
    if (::audible(spot)) last = &spot;
  if (last == nullptr && came[0].out != NONE) return unplayed(came);
  const Spot &end = last == nullptr ? came.back() : *last;
  const Node &node = held(end.node);
  const String &root = node.seat == Node::ROOT ? node.name : node.claim;
  return joining(
    {.key = ::LOOSE,
     .said = {named(node)},
     .place = DEVICE,
     .at = {.track = entered(root), .node = node.name}},
    ::wanted(end));
}
