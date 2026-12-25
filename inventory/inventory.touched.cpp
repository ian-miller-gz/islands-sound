// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "inventory.internal.hpp"

namespace {

SOUND::Touched held;
Whole counted = 0, landed = 0;
Whole all = 0;
Vector<Whole> stirs, edits;

void raised(Vector<Whole> &counts, Whole stock) {
  if (stock >= counts.size()) counts.resize(stock + 1, 0);
  counts[stock] = ::counted;
}

auto late(const Vector<Whole> &counts, Whole stock) -> Whole {
  return stock < counts.size() ? std::max(counts[stock], ::all) : ::all;
}

void named(Vector<Whole> &rows, Whole row) {
  if (!std::ranges::contains(rows, row)) rows.push_back(row);
}

}  // namespace

auto SOUND::INVENTORY::counted() -> Whole { return ::counted; }

auto SOUND::INVENTORY::landed() -> Whole { return ::landed; }

auto SOUND::INVENTORY::stirred(Whole stock) -> Whole {
  return ::late(::stirs, stock);
}

auto SOUND::INVENTORY::edited(Whole stock) -> Whole {
  return ::late(::edits, stock);
}

auto SOUND::INVENTORY::touched() -> const Touched & { return ::held; }

void SOUND::INVENTORY::settled() { ::held = {}; }

void SOUND::INVENTORY::stir() {
  ++::counted;
  ::all = ::counted;
  ::held.whole = true;
}

void SOUND::INVENTORY::stir(Whole stock) {
  ++::counted;
  ::raised(::stirs, stock);
  ::raised(::edits, stock);
  ::named(::held.stocks, stock);
}

void SOUND::INVENTORY::derived(Whole stock, Whole mark) {
  ++::counted;
  ++::landed;
  ::named(::held.stocks, stock);
  ::named(::held.entered, mark);
}

void SOUND::INVENTORY::landed(Whole stock) {
  derived(stock, held().stocks[stock].take.lanes.mark());
  ::raised(::stirs, stock);
}
