// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.model.hpp"

namespace SOUND::GRAPH {

auto channel(const String &root, Whole out, Whole channel) -> Flag;

auto force(const String &root, Whole out, const Force &force) -> Flag;

namespace GET {

auto channel(const String &root, Whole out) -> Whole;

}  // namespace GET

}  // namespace SOUND::GRAPH
