// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../gates.hpp"
#include "../../kind.hpp"
#include "../../script.hpp"
#include "../../text.hpp"
#include "graph.browse.internal.hpp"
#include "graph.internal.hpp"
#include "graph.seat.dress.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TYPED = "node";
constexpr STRING::Hot WORDS[] = {
  "instrument", "effect", "shaper", "controller", "plugin"};
static_assert(SOUND::KIND::named(WORDS));
static_assert(std::size(WORDS) == VIEWS::WIRED::BROWSE::PLUGINS + 1);
constexpr STRING::Hot LOST = "missing";
constexpr STRING::Hot MISSING = "graph.node.missing";
constexpr STRING::Hot LEAD = "graph.node.channel";
constexpr Whole FIRST = 1;

struct Dress {
  auto (*worn)(const Node &node) -> Flag;
  STRING::Hot word;
};

auto rooted(const Node &node) -> Flag { return node.seat == Node::ROOT; }
auto taking(const Node &node) -> Flag { return node.seat == Node::RECORD; }
auto ticking(const Node &node) -> Flag { return node.clock; }
auto lost(const Node &node) -> Flag { return GRAPH::missing(node.name); }

constexpr Dress DRESSES[] = {
  {::rooted, "root"},
  {::taking, "record"},
  {::ticking, "clock"},
  {::lost, ::LOST}};

auto told(const Node &node) -> String {
  if (SCRIPT::executor(node.name) || GATES::gate(node.name))
    return VIEWS::WIRED::said(node);
  if (GRAPH::missing(node.name)) return TEXT::get(::MISSING);
  const String lacking = VIEWS::lacking(node.name);
  return lacking.empty() ? VIEWS::device(node.name) : lacking;
}

}  // namespace

auto SOUND::VIEWS::WIRED::dressed(const Node &node) -> String {
  for (const Dress &dress : ::DRESSES)
    if (dress.worn(node)) return String(::TYPED) + dress.word;
  return String(::TYPED) +
         ::WORDS[BROWSE::shelved(
           GRAPH::takes(node.plugin), GRAPH::gives(node.plugin))];
}

auto SOUND::VIEWS::WIRED::surfaced(const Node &node) -> Flag {
  return node.seat == Node::PLUGIN &&
         (GRAPH::bound(node.plugin) || GRAPH::missing(node.name) ||
          GRAPH::starved(node.name) != NONE || SCRIPT::executor(node.name) ||
          GATES::gate(node.name) || node.channel != NONE);
}

auto SOUND::VIEWS::WIRED::dotted(const Node &node) -> Flag {
  return node.seat != Node::ROOT && node.seat != Node::RECORD;
}

auto SOUND::VIEWS::WIRED::subtitled(const Node &node) -> String {
  const String told = ::told(node);
  if (node.channel == NONE) return told;
  const String held = TEXT::fill(::LEAD, node.channel + ::FIRST);
  return told.empty() ? held : std::format("{} {}", told, held);
}
