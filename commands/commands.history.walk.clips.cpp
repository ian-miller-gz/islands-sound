// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.history.walk.hpp"

using namespace SOUND;

void SOUND::COMMANDS::WALK::placed(const Vector<Placement> &spans) {
  for (const Placement &one : spans)
    TIMELINE::place(
      INVENTORY::held(), one.track, one.lane, one.placement, one.span);
}

void SOUND::COMMANDS::WALK::lifted(const Vector<Placement> &spans) {
  for (Whole back = spans.size(); back > 0; --back)
    TIMELINE::lift(
      spans[back - 1].track, spans[back - 1].lane, spans[back - 1].placement);
}

void SOUND::COMMANDS::WALK::spanned(const Edit &edit, Flag back) {
  const Vector<Placement> &spans = edit.placements;
  for (Whole one = 0; one < spans.size(); ++one) {
    const Placement &at = spans[back ? spans.size() - 1 - one : one];
    TIMELINE::restate(
      at.track, at.lane, at.placement, back ? at.span : at.was,
      back ? at.was : at.span, false);
  }
}

void SOUND::COMMANDS::WALK::relaid(const Edit &edit, Flag back) {
  for (const Vector<Placement> *rows : {&edit.relaid, &edit.shelved})
    for (Whole one = 0; one < rows->size(); ++one) {
      const Placement &at = (*rows)[back ? rows->size() - 1 - one : one];
      TIMELINE::restate(
        at.track, at.lane, at.placement, back ? at.span : at.was,
        back ? at.was : at.span, rows == &edit.shelved);
    }
}

void SOUND::COMMANDS::WALK::driven(const Edit &edit, Flag back) {
  for (Whole one = 0; one < edit.maps.size(); ++one) {
    const Mapping &said = edit.maps[back ? edit.maps.size() - 1 - one : one];
    TIMELINE::map(said.track, said.lane, back ? said.stood : said.map);
  }
}
