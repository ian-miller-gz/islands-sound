// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <sstream>

#include "../graph.hpp"

namespace SOUND::SESSION {

constexpr STRING::Hot GROUP = "n";

auto speaks(const String &tag) -> Flag;

void marked(const String &tag, std::istringstream &line, Node &node);

auto grouped(const Node &node) -> String;

}  // namespace SOUND::SESSION
