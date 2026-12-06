// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>
#include <island/audio.hpp>
#include <island/midi.hpp>

#include "../graph.hpp"
#include "../history.hpp"
#include "../timeline.hpp"
#include "../commands.hpp"
#include "../control.hpp"
#include "../kind.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, 10);
}

auto tailed(const SHELL::Session &session, Whole from) -> String {
  String device;
  for (Whole at = from; at < session.arguments.size(); ++at)
    device += (at == from ? "" : " ") + session.arguments[at];
  return device;
}

auto listed(const String &device) -> Flag {
  for (const AUDIO::INPUT::Device &row : AUDIO::INPUT::GET::devices())
    if (row.name == device) return true;
  for (const AUDIO::OUTPUT::Device &row : AUDIO::OUTPUT::GET::devices())
    if (row.name == device) return true;
  for (const MIDI::Device &row : MIDI::GET::devices())
    if (row.name == device) return true;
  return false;
}

auto firsts(const String &node, const String &root) -> Vector<Whole> {
  const Vector<Port> &outs = GRAPH::held().nodes[GRAPH::at(root)].outs;
  Vector<Whole> lanes;
  for (const Port &in : GRAPH::held().nodes[GRAPH::at(node)].ins) {
    const auto lane = std::ranges::find(outs, in.kind, &Port::kind);
    const Flag fed = KIND::channelled(in.kind) && lane != outs.end();
    lanes.push_back(fed ? Whole(lane - outs.begin()) : NONE);
  }
  return lanes;
}

}  // namespace

void SOUND::COMMANDS::io(SHELL::Session &session) {
  for (const AUDIO::INPUT::Device &row : AUDIO::INPUT::GET::devices())
    session.print(std::format(
      "io in {} channels {} rate {}", row.name, row.channels, row.rate));
  for (const AUDIO::OUTPUT::Device &row : AUDIO::OUTPUT::GET::devices())
    session.print(std::format(
      "io out {} channels {} rate {}", row.name, row.channels, row.rate));
  for (const MIDI::Device &row : MIDI::GET::devices())
    session.print(std::format("io midi {}", row.name));
  for (const String &node : GRAPH::inputs())
    session.print(std::format(
      "io input {} {} channel {} routed {}", node, GRAPH::device(node),
      MIDIIN::said(channel(node)), CONTROL::routed(node)));
}

void SOUND::COMMANDS::surface(SHELL::Session &session) {
  if (session.arguments.size() < 4)
    return session.print(
      "surface <track> <input|output|midiout|midiin> <device ...>");
  const Whole track = ::counted(session.arguments[1]);
  if (track >= TIMELINE::held().tracks.size())
    return session.print("surface refused: no such track");
  const String root = TIMELINE::held().tracks[track].root;
  if (!GRAPH::rooted(root))
    return session.print("surface refused: track lacks root");
  const String &plugin = session.arguments[2];
  if (!GRAPH::bound(plugin))
    return session.print("surface refused: input, output, midiout, midiin");
  const String device = ::tailed(session, 3);
  const String node = GRAPH::surface(plugin, device);
  if (node.empty())
    return session.print(
      ::listed(device)
        ? std::format("surface refused: {} would not open", device)
        : std::format("surface refused: no device named {}", device));
  GRAPH::claim(node, root);
  HISTORY::record(feed(node, root, ::firsts(node, root)));
  session.print(std::format("surface {} {} on {}", node, plugin, device));
}
