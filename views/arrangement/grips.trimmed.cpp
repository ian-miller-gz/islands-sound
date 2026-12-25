// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "grips.internal.hpp"
#include "sketch.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;

auto earlier(const Box &box, const Stock &stock, Whole moved) -> Whole {
  if (box.from >= moved) return box.from - moved;
  const Whole cycle = INVENTORY::length(stock);
  if (cycle == 0) return 0;
  return (box.from % cycle + cycle - moved % cycle) % cycle;
}

auto carried(const Box &box, const Stock &stock, Integer by) -> Whole {
  const auto span = VIEWS::ARRANGEMENT::clip(box, box);
  const Whole opens = TIMELINE::RATIO::lasting(span, box.from);
  return Integer(opens) + by < 0 ? TIMELINE::READING::carried(box.stock)
                                 : INVENTORY::carried(stock);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::trimmed(const Box &box, Integer by) -> Whole {
  const Inventory &pool = INVENTORY::held();
  if (box.stock >= pool.stocks.size()) return box.from;
  const Stock &stock = pool.stocks[box.stock];
  if (stock.kind == KIND::AUDIO)
    return TIMELINE::RATIO::advanced(
      clip(box, box), ::carried(box, stock, by), by);
  const Whole moved = stocked(box, Whole(by < 0 ? -by : by));
  return by < 0 ? ::earlier(box, stock, moved) : box.from + moved;
}
