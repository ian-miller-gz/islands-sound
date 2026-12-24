// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../inventory.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.change.hpp"
#include "commands.change.laid.hpp"
#include "commands.events.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

struct Lay {
  const Clip &ruler;
  const Vector<Tempo> &stood, &stands;
  auto operator()(Whole offset) const -> Whole {
    return TIMELINE::carried(ruler, offset, stood, stands);
  }
};

template <typename Row>
void laid(Vector<Row> &rows, const ::Lay &lay) {
  for (Row &row : rows) row.at = lay(row.at);
}

auto said(Change change) -> Change {
  change.stood = COMMANDS::stated(change);
  COMMANDS::state(change, change.now);
  return change;
}

void cued(Vector<Change> &changes, Whole stock, const ::Lay &lay) {
  const Vector<Event> events = INVENTORY::held().stocks[stock].events;
  Vector<Change> fresh;
  Whole floor = 0;
  for (const Event &event : events) {
    const Whole at = std::max(lay(event.at), floor);
    floor = at + 1;
    if (at == event.at) continue;
    const Change gone = {
      .word = HISTORY::WORD::EVENT, .at = std::format("{} {}", stock, event.at)};
    fresh.push_back(
      {.word = HISTORY::WORD::EVENT,
       .at = std::format("{} {}", stock, at),
       .now = COMMANDS::stated(gone)});
    changes.push_back(::said(gone));
  }
  for (const Change &one : fresh) changes.push_back(::said(one));
}

void stocked(Vector<Change> &changes, const ::Lay &lay) {
  const Whole stock = lay.ruler.stock;
  if (stock >= INVENTORY::held().stocks.size()) return;
  Stock held = INVENTORY::held().stocks[stock];
  ::laid(held.turns, lay);
  ::laid(held.choices, lay);
  ::laid(held.curve.points, lay);
  INVENTORY::content(stock, held);
  ::cued(changes, stock, lay);
  if (held.length != 0 && lay(held.length) != held.length)
    changes.push_back(::said(
      {.word = HISTORY::WORD::LENGTH,
       .at = std::format("{}", stock),
       .now = std::format("{}", lay(held.length))}));
  HISTORY::wrote(HISTORY::WORD::TEMPO, stock, INVENTORY::held().stocks[stock]);
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::carrying(const Change &change) -> Carry {
  if (!relays(change)) return {};
  Carry carry = {TRANSPORT::held().tempos, TIMELINE::ruling()};
  if (carry.rulers.empty()) return carry;
  HISTORY::begin();
  for (const Clip &ruler : carry.rulers)
    if (ruler.stock < INVENTORY::held().stocks.size())
      HISTORY::take(ruler.stock, INVENTORY::held().stocks[ruler.stock]);
  return carry;
}

void SOUND::COMMANDS::CHANGE::carried(const Carry &carry, Flag written) {
  if (carry.rulers.empty()) return;
  Vector<Change> changes;
  const Vector<Tempo> stands = TRANSPORT::held().tempos;
  if (written)
    for (const Clip &ruler : carry.rulers)
      ::stocked(changes, {ruler, carry.stood, stands});
  if (!changes.empty())
    HISTORY::record(
      {.act = HISTORY::WORD::TEMPO,
       .verb = Edit::CHANGED,
       .changes = changes});
  HISTORY::end();
}
