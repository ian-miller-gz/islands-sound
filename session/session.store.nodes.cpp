// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.internal.hpp"

auto SOUND::SESSION::berthed(std::istringstream &line) -> Berth {
  Berth berth;
  line >> berth.across >> berth.down;
  berth.page = rest(line);
  return berth;
}

auto SOUND::SESSION::laned(std::istringstream &line) -> Port {
  Port in;
  line >> in.lane;
  return in;
}

void SOUND::SESSION::bypassed(std::istringstream &line, Vector<Port> &outs) {
  Whole out = 0;
  line >> out;
  if (out >= outs.size()) outs.resize(out + 1);
  outs[out].bypassed = true;
}

auto SOUND::SESSION::lanes(const Node &node) -> String {
  String text;
  for (const Port &in : node.ins)
    if (in.lane != NONE) text += std::format("a {}\n", in.lane);
  for (Whole out = 0; out < node.outs.size(); ++out)
    if (node.outs[out].bypassed) text += std::format("b {}\n", out);
  return text;
}

auto SOUND::SESSION::scripted(const Node &node) -> String {
  return node.script.empty() ? String() : std::format("x {}\n", node.script);
}
