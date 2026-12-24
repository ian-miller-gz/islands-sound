// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../commands.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

auto handed(
  const String &node, const CONTROL::Heard &heard, const COMMANDS::Edged &edged,
  Flag direct) -> Flag {
  Flag handed = false;
  const Whole arrived = CONTROL::arrival(heard.message);
  const Vector<GRAPH::Reach> reaches = GRAPH::reaches(node, edged.kind);
  for (Whole at = 0; at < reaches.size(); ++at)
    if (COMMANDS::chosen(reaches, at, heard.message.channel))
      handed =
        direct ||
        GRAPH::hand(reaches[at].root, reaches[at].lane, edged.edge, arrived) ||
        handed;
  for (const String &plug : GRAPH::sinks(node, edged.kind))
    handed = direct || GRAPH::hand(plug, NONE, edged.edge, arrived) || handed;
  return handed;
}

auto delivered(
  const String &node, const CONTROL::Heard &heard, const COMMANDS::Edged &edged)
  -> Flag {
  if (!COMMANDS::admits(node, heard)) return false;
  const Flag direct =
    edged.kind == KIND::NOTES && COMMANDS::direct(heard.message);
  const Flag handed = ::handed(node, heard, edged, direct);
  if (!handed) return false;
  CONTROL::route(node);
  if (!direct && edged.edge.kind == AUDIO::PLUGIN::Event::NOTE_ON)
    RENDER::LIVE::count();
  return true;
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

auto SOUND::COMMANDS::admits(const String &node, const CONTROL::Heard &heard)
  -> Flag {
  if (GRAPH::device(node) != heard.device) return false;
  const Whole held = channel(node);
  return held == 0 || held == heard.message.channel + 1;
}

auto SOUND::COMMANDS::chosen(
  const Vector<GRAPH::Reach> &reaches, Whole at, Whole channel) -> Flag {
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
