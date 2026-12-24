// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

auto changed(const Edit &edit, const Placement &gone) -> Flag {
  const auto stands = [&](const Placement &one) {
    return one.track == gone.track && one.lane == gone.lane &&
           one.span.at == gone.span.at && one.span.frames == gone.span.frames &&
           !COMMANDS::LANDED::named(one.span.stock);
  };
  return std::ranges::any_of(edit.placements, stands);
}

}  // namespace

auto SOUND::COMMANDS::LANDED::named(Whole stock) -> Flag {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  const String mark(NAMED, String(NAMED).find('{'));
  return stock < stocks.size() && stocks[stock].name.starts_with(mark);
}

void SOUND::COMMANDS::LANDED::spared(const Edit &edit, Flag back) {
  if (edit.act != ACT && edit.act != RESTORED && edit.act != DISCARDED) return;
  if (!edit.shelved.empty()) return reshelved(edit.shelved, back);
  if (edit.act == RESTORED)
    for (const Placement &one : edit.placements)
      if (back)
        TIMELINE::spare(one.track, one.lane, one.was);
      else
        TIMELINE::unspare(one.track, one.lane, one.was);
  if (edit.act == DISCARDED)
    for (const Placement &one : edit.relaid)
      if (back)
        TIMELINE::spare(one.track, one.lane, one.span, one.placement);
      else
        TIMELINE::unspare(one.track, one.lane, one.span, one.placement);
  if (edit.act != ACT && edit.act != RESTORED) return;
  for (const Placement &one : edit.gone)
    if (edit.act == ACT && ::changed(edit, one))
      continue;
    else if (back)
      TIMELINE::unspare(one.track, one.lane, one.span);
    else
      TIMELINE::spare(one.track, one.lane, one.span);
}
