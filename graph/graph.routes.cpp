// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>

#include "graph.internal.hpp"
#include "graph.routes.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Table;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

Table tables[GRAPH::PLAN::SIDES];
THREADS::Shared<Whole> face{0};
THREADS::Shared<Whole> taken{0};
Whole counts[GRAPH::PLAN::SIDES] = {};
Whole counted = 0;
Whole writing = 0;
Whole last = 0;
Flag filled = false;

}  // namespace

auto SOUND::GRAPH::ROUTES::spare() -> Table * {
  if (::taken.load(memory_order_acquire) != ::counted) return nullptr;
  ::writing = 1 - ::face.load(memory_order_relaxed);
  ::tables[::writing].size = 0;
  ::filled = true;
  return &::tables[::writing];
}

void SOUND::GRAPH::ROUTES::publish() {
  if (!::filled) return;
  ::filled = false;
  ::last = ::writing;
  ::counts[::writing] = ++::counted;
  ::face.store(::writing, memory_order_release);
}

auto SOUND::GRAPH::ROUTES::adopt() -> const Table & {
  const Whole live = ::face.load(memory_order_acquire);
  ::taken.store(::counts[live], memory_order_release);
  return ::tables[live];
}

auto SOUND::GRAPH::ROUTES::routed(Whole port) -> Flag {
  const Table &table = ::tables[::last];
  for (Whole row = 0; row < table.size; ++row)
    if (table.routes[row].port == port) return true;
  return false;
}

auto SOUND::GRAPH::ROUTES::stand(const String &node) -> const Stand * {
  const Whole stood = at(node);
  return stood == NONE ? nullptr : &GRAPH::stand(stood);
}
