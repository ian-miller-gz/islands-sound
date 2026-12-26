// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../kind.hpp"
#include "../score.hpp"

namespace SOUND {

struct Port {
  Whole kind = KIND::AUDIO;
  String name;
  String type;
  Whole lane = NONE;
  Flag bypassed = false;
  Whole channel = NONE;
  Force force;
  Whole number = NONE;
};

struct Berth {
  String page;
  Float across = NONE, down = NONE;
};

struct Node {
  enum Seat : Whole { PLUGIN, ROOT, RECORD };
  Whole seat = PLUGIN;
  String name;
  String plugin;
  Vector<Port> ins, outs;
  Float across = NONE, down = NONE;
  String claim;
  Flag quiet = false;
  String device;
  Whole lane = 0;
  Flag clock = false;
  Vector<Berth> berths;
  String script;
  Whole channel = NONE;
};

struct Wire {
  String from;
  Whole out = 0;
  String to;
  Whole in = 0;
  auto operator==(const Wire &) const -> Flag = default;
};

enum class Side { IN, OUT };

struct Graph {
  Vector<Node> nodes;
  Vector<Wire> wires;
  Vector<Wire> slack;
};

}  // namespace SOUND
