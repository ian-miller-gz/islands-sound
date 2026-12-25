// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.internal.hpp"
#include "graph.routes.hpp"

namespace {
using namespace SOUND;

GRAPH::ROUTES::Table table;

}  // namespace

void SOUND::GRAPH::ROUTES::state(const Table &routes) {
  if (routes == ::table) return;
  ::table = routes;
  PLAN::owe();
}

auto SOUND::GRAPH::ROUTES::stated() -> const Table & { return ::table; }

auto SOUND::GRAPH::ROUTES::routed(Whole port) -> Flag {
  for (Whole row = 0; row < ::table.size; ++row)
    if (::table.routes[row].port == port) return true;
  return false;
}

auto SOUND::GRAPH::ROUTES::stand(const String &node) -> const Stand * {
  const Whole stood = at(node);
  return stood == NONE ? nullptr : &GRAPH::stand(stood);
}
