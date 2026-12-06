// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.model.hpp"

namespace SOUND::GRAPH {

struct Destination {
  String node;
  Flag wired = false, heard = false;
};

auto takers(const String &root, Whole kind) -> Vector<String>;

auto destinations(const String &root, Whole out) -> Vector<Destination>;

auto hears(const String &node, const String &root, Whole out) -> Flag;

}  // namespace SOUND::GRAPH
