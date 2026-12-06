// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../inventory.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BENT = "bend";
constexpr Float BOW = 30.0f;
constexpr Float LIMIT = 4.0f;

struct Hold {
  Whole row = NONE;
  Float bend = 0.0f;
};
Hold holding;

auto bent(Whole row, Float travel) -> Float {
  return std::clamp(
    VIEWS::SIGNALS::shown()[row].bend + travel / ::BOW, -::LIMIT, ::LIMIT);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::bend() {
  const GUI::Handle page = document();
  ::holding = {};
  const Whole rows = std::min(handled(), shown().size());
  for (Whole row = 0; row < rows; ++row) {
    const Float travel = travelled(row);
    const String id = handle(row);
    if (GUI::GET::moved(page, id.c_str())) {
      unseat(row);
      bow(row, ::bent(row, travel));
    } else if (travel != 0.0f)
      ::holding = {row, ::bent(row, travel)};
  }
}

void SOUND::VIEWS::SIGNALS::bow(Whole row, Float bend) {
  const Vector<Point> &rows = shown();
  if (row >= rows.size() || rows[row].index == NONE) return;
  const Whole stock = rows[row].stock;
  if (bend == rows[row].bend || stock >= INVENTORY::held().stocks.size())
    return;
  HISTORY::take(stock, INVENTORY::held().stocks[stock]);
  INVENTORY::bend(stock, rows[row].index, bend);
  HISTORY::wrote(::BENT, stock, INVENTORY::held().stocks[stock]);
}

auto SOUND::VIEWS::SIGNALS::held() -> Whole { return ::holding.row; }

auto SOUND::VIEWS::SIGNALS::bowed(Whole row) -> Float {
  if (row == ::holding.row) return ::holding.bend;
  return row < shown().size() ? shown()[row].bend : 0.0f;
}
