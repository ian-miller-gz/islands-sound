// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "piano.ledger.hpp"
#include "piano.spans.hpp"

void SOUND::VIEWS::ROLL::took(Whole stock) {
  const Inventory &pool = INVENTORY::held();
  HISTORY::take(stock, pool.stocks[stock]);
  const Stock &held = pool.stocks[stock];
  if (held.kind != KIND::NOTES || held.length != 0) return;
  const Whole bar = barred();
  const Whole content = std::max<Whole>(INVENTORY::carried(held), 1);
  INVENTORY::length(stock, (content + bar - 1) / bar * bar);
}
