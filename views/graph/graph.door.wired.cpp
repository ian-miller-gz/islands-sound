// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../history.hpp"
#include "graph.door.wired.hpp"
#include "graph.keys.hpp"

namespace {
using namespace SOUND;
namespace WIRED = SOUND::VIEWS::WIRED;

constexpr STRING::Hot WIRE = "wire";
constexpr STRING::Hot UNWIRE = "unwire";

auto lane(Whole kind) -> Whole {
  const String root = WIRED::steering();
  return root.empty() ? NONE : WIRED::laned(WIRED::held(root), kind);
}

auto tapped(const String &feed, Whole kind) -> Whole {
  if (feed == WIRED::steering()) return ::lane(kind);
  return WIRED::first(WIRED::held(feed).outs, kind);
}

auto hooked(const Wire &wire) -> STRING::Hot {
  if (!GRAPH::hookup(wire.from, wire.out, wire.to, wire.in))
    return GRAPH::refusal(wire.from, wire.out, wire.to, wire.in);
  HISTORY::record({.act = ::WIRE, .graph = {.wires = {wire}}});
  return "";
}

auto inserted(const Wire &taken, Whole out) -> STRING::Hot {
  for (const Wire &wire : WIRED::fed(taken.from, taken.out, taken.to)) {
    const Wire drawn = {taken.to, out, wire.to, wire.in};
    const STRING::Hot why = GRAPH::refusal(drawn.from, out, wire.to, wire.in);
    if (why[0] != '\0') return why;
    GRAPH::unwire(wire.from, wire.out, wire.to, wire.in);
    HISTORY::record(
      {.act = ::UNWIRE, .verb = Edit::REMOVED, .graph = {.wires = {wire}}});
    ::hooked(drawn);
  }
  return "";
}

auto joined(const String &plug, Whole kind) -> STRING::Hot {
  const String end = WIRED::end(plug, kind, ::lane(kind));
  if (end.empty()) return "";
  const Whole out = WIRED::first(WIRED::held(plug).outs, kind);
  STRING::Hot why = "";
  for (const Wire &wire : WIRED::fed(end, ::tapped(end, kind), plug))
    if (why[0] == '\0') why = ::hooked({plug, out, wire.to, wire.in});
  return why;
}

}  // namespace

auto SOUND::VIEWS::WIRED::wired(const String &node) -> STRING::Hot {
  const Vector<Whole> takes = GRAPH::takes(held(node).plugin);
  if (takes.empty()) return "";
  const Whole kind = takes.front();
  const Vector<String> picked = chosen(document());
  const String feed =
    picked.size() == 1 ? picked.front() : end(node, kind, ::lane(kind));
  if (GRAPH::at(feed) == NONE) return "";
  const Wire taken = {
    feed, ::tapped(feed, kind), node, first(held(node).ins, kind)};
  if (const STRING::Hot refused = ::hooked(taken); refused[0] != '\0')
    return refused;
  const Vector<Whole> gives = GRAPH::gives(held(node).plugin);
  if (std::ranges::contains(gives, kind))
    return ::inserted(taken, first(held(node).outs, kind));
  for (const Whole other : gives)
    if (other != kind) return ::joined(node, other);
  return "";
}
