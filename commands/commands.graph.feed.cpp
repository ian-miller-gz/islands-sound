// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../graph.hpp"
#include "../kind.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot SURFACE = "surface";
constexpr char APART = ' ';
constexpr Whole BASE = 10;

auto laned(const String &root, Whole kind) -> Whole {
  const Vector<Port> &outs = GRAPH::held().nodes[GRAPH::at(root)].outs;
  for (Whole out = 0; out < outs.size(); ++out)
    if (outs[out].kind == kind) return out;
  return NONE;
}

void admitted(Edit &edit, const String &root, Whole lane) {
  if (lane == NONE || GRAPH::admitted(root, lane) != NONE) return;
  GRAPH::admit(root, lane, true);
  edit.changes.push_back(
    {.word = COMMANDS::ADMIT,
     .at = std::format("{}{}{}", root, APART, lane),
     .now = HISTORY::WORD::ON,
     .stood = HISTORY::WORD::OFF});
}

void wired(
  Edit &edit, const String &node, Whole out, Whole kind, const String &root) {
  const Whole in = GRAPH::admitted(root, ::laned(root, kind));
  if (in == NONE || GRAPH::refusal(node, out, root, in)[0] != '\0') return;
  GRAPH::hookup(node, out, root, in);
  edit.graph.wires.push_back(GRAPH::held().wires.back());
}

void heard(
  Edit &edit, const String &node, const String &root,
  const Vector<Whole> &lanes) {
  for (Whole in = 0; in < lanes.size(); ++in)
    if (lanes[in] != NONE && GRAPH::hookup(root, lanes[in], node, in))
      edit.graph.wires.push_back(GRAPH::held().wires.back());
}

}  // namespace

auto SOUND::COMMANDS::feed(
  const String &node, const String &root, const Vector<Whole> &lanes) -> Edit {
  Edit edit = {.act = ::SURFACE};
  edit.graph.nodes.push_back(GRAPH::held().nodes[GRAPH::at(node)]);
  if (!GRAPH::rooted(root)) return edit;
  const Vector<Port> outs = GRAPH::held().nodes[GRAPH::at(node)].outs;
  for (const Port &out : outs)
    if (out.kind != KIND::AUDIO)
      ::admitted(edit, root, ::laned(root, out.kind));
  for (Whole out = 0; out < outs.size(); ++out)
    if (outs[out].kind != KIND::AUDIO)
      ::wired(edit, node, out, outs[out].kind, root);
  ::heard(edit, node, root, lanes);
  return edit;
}

void SOUND::COMMANDS::readmit(const Edit &edit, Flag standing) {
  const Vector<Change> &changes = edit.changes;
  for (Whole one = 0; one < changes.size(); ++one) {
    const Change &said = changes[standing ? one : changes.size() - 1 - one];
    const Whole apart = said.at.rfind(::APART);
    if (said.word != ADMIT || apart == String::npos) continue;
    const Whole lane =
      std::strtoul(said.at.c_str() + apart + 1, nullptr, ::BASE);
    GRAPH::admit(said.at.substr(0, apart), lane, standing);
  }
}
