// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../timeline.hpp"
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;
using DIAGNOSIS::Voice;

constexpr STRING::Hot LIVE = "why.device.live";
constexpr STRING::Hot UNFED = "why.device.unfed";

auto spotted(Whole node) -> DIAGNOSIS::Spot {
  const Node &held = DIAGNOSIS::held(node);
  if (held.seat != Node::ROOT) return {.node = node};
  return {node, DIAGNOSIS::first(held.outs, KIND::AUDIO)};
}

auto input(Whole node) -> const Node * {
  const Whole clock = GRAPH::at(GRAPH::clock());
  for (Whole each = 0; each < GRAPH::held().nodes.size(); ++each) {
    const Node &from = DIAGNOSIS::held(each);
    if (from.seat != Node::PLUGIN || !GRAPH::bound(from.plugin)) continue;
    if (each == clock || each == node) continue;
    if (DIAGNOSIS::among(DIAGNOSIS::reached({.node = each}), node))
      return &from;
  }
  return nullptr;
}

auto unfed(Whole node) -> Cause {
  const Node &held = DIAGNOSIS::held(node), *live = ::input(node);
  const String &root = held.seat == Node::ROOT ? held.name : held.claim;
  Cause cause = {
    .key = live == nullptr ? ::UNFED : ::LIVE,
    .said = {DIAGNOSIS::named(held)},
    .place = DIAGNOSIS::DEVICE,
    .at = {.track = DIAGNOSIS::entered(root), .node = held.name}};
  if (live != nullptr) cause.said.push_back(live->name);
  return cause;
}

auto entering(const String &root) -> Flag {
  for (const Wire &wire : GRAPH::held().wires) {
    const Whole from = GRAPH::at(wire.from);
    if (wire.to == root && from != NONE)
      if (DIAGNOSIS::held(from).claim != root) return true;
  }
  return false;
}

}  // namespace

auto SOUND::DIAGNOSIS::fed(Whole node, Voice &heard) -> Cause {
  const Whole mark = TRANSPORT::mark(), clock = GRAPH::at(GRAPH::clock());
  if (clock == NONE) return {};
  const Cause own = crossed(::spotted(node), clock, {.from = mark, .to = mark});
  if (*own.key != '\0') return own;
  Vector<Voice> voices;
  for (const Voice &voice : voiced(NONE)) {
    const Whole root = GRAPH::at(TIMELINE::held().tracks[voice.track].root);
    if (root != NONE && among(reached({root, voice.lane}), node))
      voices.push_back(voice);
  }
  return voices.empty() ? ::unfed(node) : weighed(voices, heard);
}

auto SOUND::DIAGNOSIS::hub(const Subject &subject) -> Whole {
  if (!subject.node.empty() && !GRAPH::rooted(subject.node))
    return GRAPH::at(subject.node);
  const Whole track =
    subject.node.empty() ? subject.track : entered(subject.node);
  if (track == NONE || subject.lane != NONE) return NONE;
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  const Whole root = GRAPH::at(held.root);
  const Flag master = held.root == GRAPH::claimed(GRAPH::clock());
  if (root == NONE || held.bus || master) return root;
  return voiced(track).empty() && ::entering(held.root) ? root : NONE;
}
