// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.plan.hpp"

namespace SOUND::GRAPH::ROUTES {

constexpr Whole ROWS = 64;

struct Route {
  Whole port = NONE;
  Whole channel = 0;
  Flag sustains = true;
  const Stand *stand = nullptr;
  Whole outs[AUDIO::PLUGIN::Event::CHANNELS] = {};
};

struct Table {
  Whole size = 0;
  Route routes[ROWS];
};

auto spare() -> Table *;

void publish();

auto adopt() -> const Table &;

auto routed(Whole port) -> Flag;

auto stand(const String &node) -> const Stand *;

}  // namespace SOUND::GRAPH::ROUTES
