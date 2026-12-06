// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.graph.hpp"
#include "session.store.internal.hpp"

using namespace SOUND;

namespace {

auto retired(const String &tag) -> Flag { return tag == "t"; }

}  // namespace

auto SOUND::SESSION::written(const Graph &wiring) -> String {
  String text;
  for (const Node &node : wiring.nodes) {
    text += std::format("s {} {}\n", node.seat, node.name);
    if (!node.plugin.empty()) text += std::format("p {}\n", node.plugin);
    if (node.across != NONE)
      text += std::format("h {} {}\n", node.across, node.down);
    for (const Berth &berth : node.berths)
      if (berth.across != NONE)
        text +=
          std::format("k {} {} {}\n", berth.across, berth.down, berth.page);
    if (!node.claim.empty()) text += std::format("c {}\n", node.claim);
    if (node.quiet) text += "q\n";
    if (!node.device.empty()) text += std::format("d {}\n", node.device);
    if (node.lane != 0) text += std::format("l {}\n", node.lane);
    if (node.clock) text += "m\n";
    text += grouped(node) + lanes(node) + scripted(node);
  }
  for (const Wire &wire : wiring.wires)
    text +=
      std::format("f {}\ne {} {} {}\n", wire.from, wire.out, wire.in, wire.to);
  for (const Wire &wire : wiring.slack)
    text +=
      std::format("g {}\ne {} {} {}\n", wire.from, wire.out, wire.in, wire.to);
  return text;
}

void SOUND::SESSION::taken(
  const String &text, Graph &wiring, Vector<Husk> &husks) {
  std::istringstream lines(text);
  String from;
  Flag slack = false;
  Whole at = 0;
  for (String held; std::getline(lines, held); ++at) {
    std::istringstream line(held);
    String tag;
    line >> tag;
    if (tag == "s") {
      Node node;
      line >> node.seat;
      node.name = rest(line);
      wiring.nodes.push_back(node);
    } else if (::retired(tag)) {
      continue;
    } else if (!speaks(tag)) {
      husked(held, at, husks);
    } else if (tag == "f" || tag == "g") {
      from = rest(line);
      slack = tag == "g";
    } else if (tag == "e") {
      Wire wire = {.from = from};
      line >> wire.out >> wire.in;
      wire.to = rest(line);
      (slack ? wiring.slack : wiring.wires).push_back(wire);
    } else if (!wiring.nodes.empty()) {
      marked(tag, line, wiring.nodes.back());
    }
  }
}
