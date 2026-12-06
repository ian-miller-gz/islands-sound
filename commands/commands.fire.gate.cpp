// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>

#include "../gates.hpp"
#include "../graph.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;
using COMMANDS::Held, COMMANDS::Sent;

constexpr STRING::Hot RAISED[] = {"true", "on"};
constexpr STRING::Hot SPOKEN[] = {"false", "true"};
constexpr STRING::Hot SWITCHES[] = {"off", "on"};

Map<String, Held> gates;

auto numbered(Flag, const String &text) -> Flag {
  return std::strtod(text.c_str(), nullptr) != 0.0;
}
auto kept(Flag was, const String &) -> Flag { return was; }
auto truthful(Flag, const String &text) -> Flag {
  return std::ranges::find(::RAISED, text) != std::end(::RAISED);
}

constexpr Flag (*READINGS[])(Flag was, const String &text) = {
  ::numbered, ::kept, ::truthful, ::kept};
static_assert(EVENT::ACT + 1 == std::size(READINGS));

auto flowing(const String &node) -> Flag {
  return std::ranges::any_of(GRAPH::held().wires, [&node](const Wire &wire) {
    return wire.to == node && wire.in == GATES::IN;
  });
}

auto flowed(const String &, Held &gate, const Event &event) -> Vector<Sent> {
  return gate.open ? Vector<Sent>{{GATES::OUT, event}} : Vector<Sent>{};
}

template <Flag Held::*truth>
auto set(const String &node, Held &gate, const Event &event) -> Vector<Sent> {
  if (event.kind < std::size(::READINGS))
    gate.*truth = ::READINGS[event.kind](gate.*truth, event.text);
  const Flag was = gate.open;
  gate.open = COMMANDS::GATED::judge(COMMANDS::GATED::op(node), gate.a, gate.b);
  if (gate.open == was || ::flowing(node)) return {};
  const Event sent = {
    .at = event.at, .kind = EVENT::TRUTH, .text = ::SPOKEN[gate.open]};
  return {{.out = GATES::OUT, .event = sent}};
}

using Take = auto (*)(const String &node, Held &gate, const Event &event)
  -> Vector<Sent>;

constexpr Take INLETS[] = {::flowed, ::set<&Held::a>, ::set<&Held::b>};
static_assert(GATES::SECOND + 1 == std::size(INLETS));

}  // namespace

auto SOUND::COMMANDS::gated(const String &node, Whole in, const Event &event)
  -> Vector<Sent> {
  Held &gate = ::gates.try_emplace(node, GATED::get(node)).first->second;
  return in < std::size(::INLETS) ? ::INLETS[in](node, gate, event)
                                  : Vector<Sent>{};
}

void SOUND::COMMANDS::gated(SHELL::Session &session) {
  for (const Node &node : GRAPH::held().nodes) {
    if (!GATES::gate(node.name)) continue;
    const Held gate = GATED::get(node.name);
    session.print(std::format(
      "gated {} {} a {} b {} {}", node.name, GATES::OPS[GATED::op(node.name)],
      ::SWITCHES[gate.a], ::SWITCHES[gate.b], GATED::STATES[gate.open]));
  }
}

auto SOUND::COMMANDS::GATED::get(const String &node) -> Held {
  const auto found = ::gates.find(node);
  if (found != ::gates.end()) return found->second;
  return {.open = judge(op(node), false, false)};
}

void SOUND::COMMANDS::GATED::sweep() {
  std::erase_if(
    ::gates, [](const auto &entry) { return !GATES::gate(entry.first); });
}

void SOUND::COMMANDS::GATED::forget() { ::gates.clear(); }
