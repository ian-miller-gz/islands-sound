// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../stretch.hpp"
#include "inventory.internal.hpp"

auto SOUND::INVENTORY::postponed(Whole stock) -> STRING::Hot {
  Take &take = standing().stocks[stock].take;
  const Heard head = heard(take.path);
  if (head.refusal[0] != '\0') return head.refusal;
  take = {
    .path = take.path,
    .lanes = {},
    .unread = true,
    .rough = head.rough,
    .stated = STRETCH::rated(head.stands, head.rate, RATE)};
  return "";
}

auto SOUND::INVENTORY::arrived(const Take &take) -> Vector<Whole> {
  Vector<Whole> reached;
  Vector<Stock> &stocks = standing().stocks;
  for (Whole stock = 0; stock < stocks.size(); ++stock) {
    Take &held = stocks[stock].take;
    if (!held.unread || held.path != take.path) continue;
    held = take;
    landed(stock);
    reached.push_back(stock);
  }
  return reached;
}
