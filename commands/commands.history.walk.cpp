// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.history.hpp"
#include "commands.internal.hpp"
#include "commands.landed.hpp"
#include "commands.history.walk.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

void restated(const Edit &edit, const Vector<Change> &changes, Flag back) {
  for (Whole one = 0; one < changes.size(); ++one) {
    const Change &said = changes[back ? changes.size() - 1 - one : one];
    if (!COMMANDS::WALK::carries(edit, said))
      COMMANDS::state(said, back ? said.stood : said.now);
  }
}

void stood(SHELL::Session &session, const Edit &edit, Flag back) {
  COMMANDS::readmit(edit, true);
  COMMANDS::rowed(edit, true);
  COMMANDS::stand(session, edit.graph);
  COMMANDS::WALK::placed(edit.placements);
  COMMANDS::WALK::driven(edit, false);
  ::restated(edit, edit.changes, back);
  COMMANDS::WALK::called(edit);
}

void dropped(const Edit &edit) {
  COMMANDS::WALK::restored(edit);
  COMMANDS::WALK::driven(edit, true);
  COMMANDS::WALK::lifted(edit.placements);
  COMMANDS::WALK::unwired(edit.graph.wires);
  for (Whole node = edit.graph.nodes.size(); node > 0; --node)
    COMMANDS::unseated(edit.graph.nodes[node - 1].name, COMMANDS::shedding());
  COMMANDS::rowed(edit, false);
  COMMANDS::readmit(edit, false);
}

void restated(const Edit &edit, Flag back) {
  if (back) COMMANDS::WALK::unwired(edit.graph.wires);
  COMMANDS::WALK::spanned(edit, back);
  COMMANDS::WALK::driven(edit, back);
  ::restated(edit, edit.changes, back);
  COMMANDS::WALK::relaid(edit, back);
  if (back) return COMMANDS::WALK::tightened(edit);
  COMMANDS::WALK::cut(edit.parted.wires);
  COMMANDS::WALK::wired(edit.graph.wires);
  COMMANDS::WALK::slackened(edit);
}

void applied(SHELL::Session &session, const Edit &taken, Flag back) {
  COMMANDS::rewrote(taken, back);
  if (taken.verb == Edit::CHANGED) return ::restated(taken, back);
  if (back) {
    COMMANDS::LANDED::spared(taken, true);
    if (taken.verb == Edit::ADDED)
      ::restated(taken, taken.changes, true), ::dropped(taken);
    else
      ::stood(session, taken, true);
    COMMANDS::WALK::placed(taken.gone);
    return COMMANDS::rewired(session, taken, true, COMMANDS::shedding());
  }
  COMMANDS::WALK::lifted(taken.gone);
  COMMANDS::rewired(session, taken, false, COMMANDS::shedding());
  COMMANDS::WALK::mapped(taken);
  if (taken.verb == Edit::ADDED)
    ::stood(session, taken, false);
  else
    ::dropped(taken), ::restated(taken, taken.changes, false);
  COMMANDS::LANDED::spared(taken, false);
}

}  // namespace

auto SOUND::COMMANDS::walked(SHELL::Session &session, Flag back) -> String {
  const Edit *entry = back ? HISTORY::undoable() : HISTORY::redoable();
  if (entry == nullptr)
    return back ? "undo refused: no edit" : "redo refused: no undone edit";
  const Edit taken = *entry;
  ::applied(session, taken, back);
  rehanded(taken, back);
  if (back) COMMANDS::WALK::strung(taken);
  HISTORY::strung();
  back ? HISTORY::undone() : HISTORY::redone();
  return std::format("{} {}", back ? "undone" : "redone", taken.act);
}
