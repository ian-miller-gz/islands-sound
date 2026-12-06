// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.internal.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

auto same(const Address &one, const Address &two) -> Flag {
  return one.node == two.node && one.parameter == two.parameter;
}

auto met(const Vector<Address> &seen, const Address &address) -> Flag {
  for (const Address &held : seen)
    if (::same(held, address)) return true;
  return false;
}

auto into(const CONTROL::Take &take, Whole elapsed, const Span &span) -> Whole {
  const Whole at = CONTROL::placed(take, elapsed);
  return at > span.from ? at - span.from : 0;
}

void plotted(
  const CONTROL::Take &take, const Address &address, const Span &span,
  Whole stock) {
  INVENTORY::aim(stock, address);
  INVENTORY::length(stock, span.to - span.from);
  for (const CONTROL::Turned &move : take.turned)
    if (::same(move.address, address))
      INVENTORY::plot(
        stock, {.at = ::into(take, move.at, span), .value = move.value});
}

}  // namespace

void SOUND::COMMANDS::LANDED::curved(const CONTROL::Take &take) {
  if (KIND::resting(KIND::LOGIC)) return;
  const Whole track = CONTROL::driven();
  const Span span = CONTROL::spanned(take);
  if (take.turned.empty() || span.to <= span.from) return;
  const Whole lane = landing(track, KIND::LOGIC);
  if (lane == NONE) return;
  covered(track, lane, span.from, span.to);
  Vector<Address> seen;
  for (const CONTROL::Turned &first : take.turned) {
    if (::met(seen, first.address)) continue;
    seen.push_back(first.address);
    const Whole stock = INVENTORY::add(
      std::format(NAMED, INVENTORY::held().stocks.size()), KIND::LOGIC);
    if (stock == NONE) continue;
    ::plotted(take, first.address, span, stock);
    TIMELINE::place(
      INVENTORY::held(), track, lane,
      {.stock = stock,
       .at = span.from,
       .from = 0,
       .frames = span.to - span.from});
  }
}
