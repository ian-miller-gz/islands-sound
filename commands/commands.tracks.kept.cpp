// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../commands.hpp"
#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "commands.history.hpp"

namespace {

SOUND::Edit shed;

}  // namespace

auto SOUND::COMMANDS::unseated(const String &node, Edit &edit) -> Flag {
  const Vector<Node> stood = GRAPH::held().nodes;
  if (!GRAPH::unseat(node, edit.swept)) return false;
  Vector<Placed> places;
  for (Whole place = 0; place < stood.size(); ++place)
    if (std::ranges::contains(edit.swept, stood[place].name))
      places.push_back({stood[place].name, place});
  HISTORY::placed(edit.kept.places, places);
  const Holdings kept = CONTROL::settle(edit.swept);
  edit.kept.values.insert(
    edit.kept.values.end(), kept.values.begin(), kept.values.end());
  edit.kept.bindings.insert(
    edit.kept.bindings.end(), kept.bindings.begin(), kept.bindings.end());
  return true;
}

auto SOUND::COMMANDS::berthed(const String &page) -> Vector<Change> {
  Vector<Change> stood;
  for (const Node &node : GRAPH::held().nodes)
    for (const Berth &berth : node.berths)
      if (berth.page == page && node.name != page && node.claim != page)
        stood.push_back(
          {.word = HISTORY::WORD::HOME,
           .at = node.name + " " + page,
           .stood = std::format("{:g} {:g}", berth.across, berth.down)});
  return stood;
}

void SOUND::COMMANDS::handed(const Holdings &kept) {
  Holdings standing;
  for (const Value &value : kept.values)
    if (GRAPH::give(value.address.node, value.address.parameter, value.value))
      standing.values.push_back(value);
  for (const Binding &binding : kept.bindings)
    if (GRAPH::at(binding.address.node) != NONE)
      standing.bindings.push_back(binding);
  CONTROL::give(standing);
  Vector<Placed> places = kept.places;
  std::ranges::sort(places, {}, &Placed::place);
  for (const Placed &one : places) GRAPH::shift(one.node, one.place);
}

auto SOUND::COMMANDS::shedding() -> Edit & { return ::shed; }

void SOUND::COMMANDS::rehanded(const Edit &taken, Flag back) {
  handed(taken.kept);
  HISTORY::keep(back, ::shed.kept);
  ::shed = {};
}
