// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.internal.hpp"
#include "commands.landed.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

void placed(const Vector<Placement> &spans) {
  for (const Placement &one : spans)
    TIMELINE::place(
      INVENTORY::held(), one.track, one.lane, one.placement, one.span);
}

void lifted(const Vector<Placement> &spans) {
  for (Whole back = spans.size(); back > 0; --back)
    TIMELINE::lift(
      spans[back - 1].track, spans[back - 1].lane, spans[back - 1].placement);
}

void stood(SHELL::Session &session, const Edit &edit) {
  COMMANDS::readmit(edit, true);
  COMMANDS::rowed(edit, true);
  COMMANDS::stand(session, edit.graph);
  ::placed(edit.placements);
  for (const Mapping &mapped : edit.maps)
    TIMELINE::map(mapped.track, mapped.lane, mapped.map);
  for (const Change &said : edit.changes) COMMANDS::state(said, said.stood);
}

void dropped(const Edit &edit) {
  for (Whole one = edit.maps.size(); one > 0; --one) {
    const Mapping &mapped = edit.maps[one - 1];
    TIMELINE::map(mapped.track, mapped.lane, mapped.stood);
  }
  ::lifted(edit.placements);
  for (Whole drawn = edit.graph.wires.size(); drawn > 0; --drawn) {
    const Wire &wire = edit.graph.wires[drawn - 1];
    GRAPH::unwire(wire.from, wire.out, wire.to, wire.in);
  }
  for (Whole node = edit.graph.nodes.size(); node > 0; --node)
    COMMANDS::unseated(edit.graph.nodes[node - 1].name, COMMANDS::shedding());
  COMMANDS::rowed(edit, false);
  COMMANDS::readmit(edit, false);
}

void restated(const Edit &edit, Flag back) {
  const Vector<Placement> &spans = edit.placements;
  for (Whole one = 0; one < spans.size(); ++one) {
    const Placement &at = spans[back ? spans.size() - 1 - one : one];
    TIMELINE::span(at.track, at.lane, at.placement, back ? at.was : at.span);
  }
  const Vector<Change> &changes = edit.changes;
  for (Whole one = 0; one < changes.size(); ++one) {
    const Change &said = changes[back ? changes.size() - 1 - one : one];
    COMMANDS::state(said, back ? said.stood : said.now);
  }
  const Vector<Placement> &relaid = edit.relaid;
  for (Whole one = 0; one < relaid.size(); ++one) {
    const Placement &at = relaid[back ? relaid.size() - 1 - one : one];
    TIMELINE::restate(at.track, at.lane, at.placement, back ? at.was : at.span);
  }
  for (const Placement &at : edit.shelved)
    TIMELINE::restate(
      at.track, at.lane, at.placement, back ? at.was : at.span, true);
}

void applied(SHELL::Session &session, const Edit &taken, Flag back) {
  COMMANDS::rewrote(taken, back);
  if (taken.verb == Edit::CHANGED) return ::restated(taken, back);
  if (back) {
    if (taken.verb == Edit::ADDED)
      ::dropped(taken);
    else
      ::stood(session, taken);
    ::placed(taken.gone);
    COMMANDS::LANDED::spared(taken, true);
    return COMMANDS::rewired(session, taken, true, COMMANDS::shedding());
  }
  ::lifted(taken.gone);
  COMMANDS::LANDED::spared(taken, false);
  COMMANDS::rewired(session, taken, false, COMMANDS::shedding());
  if (taken.verb == Edit::ADDED)
    ::stood(session, taken);
  else
    ::dropped(taken);
}

}  // namespace

auto SOUND::COMMANDS::walked(SHELL::Session &session, Flag back) -> String {
  const Edit *entry = back ? HISTORY::undoable() : HISTORY::redoable();
  if (entry == nullptr)
    return back ? "undo refused: no edit" : "redo refused: no undone edit";
  const Edit taken = *entry;
  ::applied(session, taken, back);
  rehanded(taken, back);
  back ? HISTORY::undone() : HISTORY::redone();
  return std::format("{} {}", back ? "undone" : "redone", taken.act);
}
