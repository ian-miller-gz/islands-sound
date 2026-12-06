// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../graph.hpp"
#include "../commands.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

auto admits(const String &node, const MIDI::Message &message) -> Flag {
  const Whole channel = COMMANDS::channel(node);
  return channel == 0 || channel == message.channel + 1;
}

auto chosen(const Vector<GRAPH::Reach> &reaches, Whole at, Whole channel)
  -> Flag {
  Whole first = NONE;
  for (Whole other = 0; other < reaches.size(); ++other) {
    if (reaches[other].root != reaches[at].root) continue;
    if (
      GRAPH::GET::channel(reaches[other].root, reaches[other].lane) == channel)
      return other == at;
    if (first == NONE) first = other;
  }
  return first == at;
}

auto delivered(
  const String &node, const CONTROL::Heard &heard,
  const COMMANDS::Edged &edged) -> Flag {
  if (GRAPH::device(node) != heard.device) return false;
  if (!::admits(node, heard.message)) return false;
  Flag handed = false;
  const Vector<GRAPH::Reach> reaches = GRAPH::reaches(node, edged.kind);
  for (Whole at = 0; at < reaches.size(); ++at)
    if (::chosen(reaches, at, heard.message.channel))
      handed =
        GRAPH::hand(reaches[at].root, reaches[at].lane, edged.edge) || handed;
  for (const String &plug : GRAPH::sinks(node, edged.kind))
    handed = GRAPH::hand(plug, NONE, edged.edge) || handed;
  if (handed) CONTROL::route(node);
  return handed;
}

auto delivered(const CONTROL::Heard &heard) -> Flag {
  const COMMANDS::Edged edged = COMMANDS::edged(heard.message);
  if (edged.kind == NONE) return false;
  Flag handed = false;
  for (const String &node : GRAPH::inputs())
    handed = ::delivered(node, heard, edged) || handed;
  return handed;
}

}  // namespace

auto SOUND::COMMANDS::deliver() -> Vector<Whole> {
  Vector<Whole> edges;
  for (const CONTROL::Heard &heard : CONTROL::heard())
    if (::delivered(heard) && heard.edge != NONE) edges.push_back(heard.edge);
  return edges;
}

auto SOUND::COMMANDS::channel(const String &node) -> Whole {
  const Float held =
    sounded({.node = node, .parameter = MIDIIN::CHANNEL}).value;
  return std::min(Whole(std::max(held, 0.0f) + 0.5f), MIDIIN::CHANNELS);
}
