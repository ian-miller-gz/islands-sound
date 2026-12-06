// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.hpp"

namespace SOUND::GRAPH {

struct Reach {
  String root;
  Whole lane = NONE;
};

auto inputs() -> Vector<String>;
auto inputs(const String &root, Whole kind) -> Vector<String>;
auto reaches(const String &node, Whole kind) -> Vector<Reach>;
auto sinks(const String &node, Whole kind) -> Vector<String>;
auto sources(const String &node, Whole kind) -> Vector<String>;
auto device(const String &node) -> String;

}  // namespace SOUND::GRAPH
