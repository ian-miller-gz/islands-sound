// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../kind.hpp"
#include "../session.hpp"
#include "../stage.hpp"
#include "../timeline.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr Float WEST = 10.0f, NORTH = 60.0f, STEP = 210.0f;

auto first(const Vector<Port> &ports, Whole kind) -> Whole {
  const auto found = std::ranges::find(ports, kind, &Port::kind);
  return found == ports.end() ? NONE : Whole(found - ports.begin());
}

auto held(const String &node) -> const Node & {
  return GRAPH::held().nodes[GRAPH::at(node)];
}

auto stood(SONG::Strip &strip, STRING::Hot plug) -> String {
  const String node = GRAPH::seat(plug);
  if (node.empty()) return {};
  SESSION::seated(plug);
  GRAPH::claim(node, strip.root);
  strip.nodes.push_back(node);
  GRAPH::home(node, ::WEST + ::STEP * Float(strip.nodes.size()), ::NORTH);
  return node;
}

void joined(
  SONG::Strip &strip, const String &from, Whole out, const String &to,
  Whole kind) {
  const Whole in = ::first(::held(to).ins, kind);
  if (out == NONE || in == NONE || !GRAPH::hookup(from, out, to, in)) return;
  strip.wires.push_back({.from = from, .out = out, .to = to, .in = in});
}

}  // namespace

void SOUND::COMMANDS::SONG::seated(
  Strip &strip, const MIDIFILE::Part &part, Laying &laying) {
  const String master = GRAPH::claimed(GRAPH::clock());
  driven(
    strip, {.node = strip.root, .parameter = STAGE::VOLUME},
    levelled(part.turns), laying);
  driven(
    strip, {.node = strip.root, .parameter = STAGE::PAN}, panned(part.turns),
    laying);
  const String voice = ::stood(strip, voiced(part));
  if (voice.empty()) return;
  ::joined(
    strip, strip.root, ::first(::held(strip.root).outs, KIND::NOTES), voice,
    KIND::NOTES);
  if (GRAPH::rooted(master)) {
    ::joined(
      strip, voice, ::first(::held(voice).outs, KIND::AUDIO), master,
      KIND::AUDIO);
    GRAPH::home(
      master, strip.root, ::WEST + ::STEP * Float(strip.nodes.size() + 1),
      ::NORTH);
  }
  driven(strip, voice, BEND, bent(part.bends), laying);
}
