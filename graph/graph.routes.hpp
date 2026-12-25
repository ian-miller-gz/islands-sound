// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../plugin.hpp"

namespace SOUND::GRAPH {

struct Stand;

}  // namespace SOUND::GRAPH

namespace SOUND::GRAPH::ROUTES {

constexpr Whole ROWS = 64;

struct Route {
  Whole port = NONE;
  Whole channel = 0;
  Flag sustains = true;
  const Stand *stand = nullptr;
  Whole outs[AUDIO::PLUGIN::Event::CHANNELS] = {};
  auto operator==(const Route &) const -> Bool = default;
};

struct Table {
  Whole size = 0;
  Route routes[ROWS];
  auto operator==(const Table &) const -> Bool = default;
};

void state(const Table &routes);

auto stated() -> const Table &;

auto routed(Whole port) -> Flag;

auto stand(const String &node) -> const Stand *;

}  // namespace SOUND::GRAPH::ROUTES
