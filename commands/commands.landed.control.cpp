// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../commands.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

auto dialled(const CONTROL::Take &take, Whole seat, const Span &span) -> Whole {
  const Whole stock = INVENTORY::add(
    std::format(COMMANDS::LANDED::NAMED, INVENTORY::held().stocks.size()),
    KIND::CONTROL);
  if (stock == NONE) return NONE;
  for (const CONTROL::Dialled &move : take.dialled) {
    if (move.seat != seat) continue;
    const Whole at = CONTROL::placed(take, move.at);
    INVENTORY::turn(
      stock, {.at = at > span.from ? at - span.from : 0,
              .number = move.number,
              .value = move.value});
  }
  INVENTORY::length(stock, span.to - span.from);
  return stock;
}

void laid(CONTROL::Take &take, Whole seat, const Span &span) {
  const CONTROL::Arm on = COMMANDS::LANDED::seated(take, seat);
  const Whole stock = on.lane == NONE ? NONE : ::dialled(take, seat, span);
  if (stock == NONE) return;
  COMMANDS::covered(on.track, on.lane, span.from, span.to);
  TIMELINE::place(
    INVENTORY::held(), on.track, on.lane,
    {.stock = stock,
     .at = span.from,
     .from = 0,
     .frames = span.to - span.from});
}

}  // namespace

void SOUND::COMMANDS::LANDED::dialled(CONTROL::Take &take) {
  const Span span = CONTROL::spanned(take);
  if (span.to <= span.from) return;
  for (Whole seat = 0; seat < take.seats.size(); ++seat)
    if (std::ranges::contains(take.dialled, seat, &CONTROL::Dialled::seat))
      ::laid(take, seat, span);
}
