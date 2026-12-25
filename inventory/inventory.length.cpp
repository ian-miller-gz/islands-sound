// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "inventory.internal.hpp"

namespace {
using namespace SOUND;

template <typename Row>
auto ended(const Vector<Row> &rows) -> Whole {
  return rows.empty() ? 0 : rows.back().at;
}

auto ended(const Vector<Note> &notes) -> Whole {
  Whole last = 0;
  for (const Note &note : notes) last = std::max(last, note.at + note.length);
  return last;
}

}  // namespace

auto SOUND::INVENTORY::carried(const Stock &stock) -> Whole {
  if (stock.kind == KIND::AUDIO)
    return stock.take.lanes.empty() ? stock.take.stated
                                    : Whole(stock.take.lanes[0].size());
  if (stock.kind == KIND::LOGIC)
    return std::max(::ended(stock.curve.points), ::ended(stock.events));
  if (stock.kind == KIND::CONTROL) return ::ended(stock.turns);
  if (stock.kind == KIND::PROGRAM) return ::ended(stock.choices);
  return ::ended(stock.score.notes);
}

auto SOUND::INVENTORY::length(const Stock &stock) -> Whole {
  if (stock.kind == KIND::NOTES && stock.length != 0) return stock.length;
  return std::max(stock.length, carried(stock));
}

auto SOUND::INVENTORY::length(Whole stock, Whole length) -> Flag {
  Inventory &pool = standing();
  if (stock >= pool.stocks.size()) return false;
  pool.stocks[stock].length = length;
  stir(stock);
  return true;
}
