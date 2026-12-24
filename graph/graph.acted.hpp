// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.hpp"

namespace SOUND::GRAPH::ACTED {

auto hookup(const String &from, Whole out, const String &to, Whole in) -> Flag;
auto unwire(const String &from, Whole out, const String &to, Whole in) -> Flag;
void restore();
void forget();

}  // namespace SOUND::GRAPH::ACTED

namespace SOUND::GRAPH {

auto relax(const Wire &wire, Whole place = NONE) -> Flag;

auto untie(const Wire &wire) -> Flag;

}  // namespace SOUND::GRAPH
