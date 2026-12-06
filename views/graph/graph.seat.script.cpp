// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/seat.hpp>

#include "../../commands.hpp"
#include "../../gates.hpp"
#include "../../script.hpp"
#include "graph.internal.hpp"
#include "graph.seat.dress.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot REFUSED = "refused";
constexpr STRING::Hot INKED = "slabink";
constexpr STRING::Hot MUTED = "muted";

Map<String, Flag> worn, opened;

auto executing(const Node &node) -> Flag { return SCRIPT::executor(node.name); }
auto gating(const Node &node) -> Flag { return GATES::gate(node.name); }

struct Logic {
  auto (*meets)(const Node &node) -> Flag;
  void (*wear)(const String &box, const Node &node);
};

const Logic LOGICS[] = {
  {::executing, VIEWS::WIRED::ran}, {::gating, VIEWS::WIRED::gated}};

auto logical(const Node &node) -> Flag {
  return std::ranges::any_of(
    ::LOGICS, [&node](const Logic &row) { return row.meets(node); });
}

void wear(const String &box, const Node &node) {
  for (const Logic &row : ::LOGICS)
    if (row.meets(node)) row.wear(box, node);
}

}  // namespace

auto SOUND::VIEWS::WIRED::said(const Node &node) -> String {
  if (::gating(node))
    return std::format(
      "{} {}", GATES::OPS[COMMANDS::GATED::op(node.name)],
      COMMANDS::GATED::STATES[COMMANDS::GATED::get(node.name).open]);
  const COMMANDS::Ran ran = COMMANDS::RUNS::get(node.name);
  return ran.refused ? ran.answer : ran.line;
}

void SOUND::VIEWS::WIRED::ran(const String &box, const Node &node) {
  const Flag refused = COMMANDS::RUNS::get(node.name).refused;
  const auto held = ::worn.find(box);
  if (held != ::worn.end() && held->second == refused) return;
  ::worn[box] = refused;
  GUI::set(
    VIEWS::document(), std::format("{}.{}", box, DEVICE).c_str(),
    GUI::Style{refused ? ::REFUSED : ::INKED});
}

void SOUND::VIEWS::WIRED::gated(const String &box, const Node &node) {
  const Flag open = COMMANDS::GATED::get(node.name).open;
  const auto held = ::opened.find(box);
  if (held != ::opened.end() && held->second == open) return;
  ::opened[box] = open;
  GUI::set(
    VIEWS::document(), std::format("{}.{}", box, DEVICE).c_str(),
    GUI::Style{open ? ::INKED : ::MUTED});
}

void SOUND::VIEWS::WIRED::ran() {
  const Vector<Node> &nodes = GRAPH::held().nodes;
  if (std::ranges::none_of(nodes, ::logical)) return;
  const Vector<Seen> seen = picture();
  const String stem = board();
  for (Whole index = 0; index < nodes.size(); ++index)
    if (seen[index].stands)
      ::wear(GUI::SAC::SEAT::named(stem.c_str(), index), nodes[index]);
}

void SOUND::VIEWS::WIRED::unworn(const String &box) {
  ::worn.erase(box);
  ::opened.erase(box);
}
