// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <iterator>

#include "../graph.hpp"
#include "../plugin.hpp"

namespace SOUND::GATES {

constexpr STRING::Hot NAME = "boolean";
constexpr STRING::Hot OPS[] = {"and", "or",   "xor", "nand",
                               "nor", "xnor", "not"};
constexpr Whole COUNT = std::size(OPS);
constexpr Whole OP = 0;
constexpr Whole IN = 0, FIRST = 1, SECOND = 2, OUT = 0;

auto gate(const String &node) -> Flag;

}  // namespace SOUND::GATES
