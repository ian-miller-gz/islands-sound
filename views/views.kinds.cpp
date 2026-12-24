// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.kinds.hpp"

#include <algorithm>
#include <format>

#include "../inventory.hpp"
#include "../kind.hpp"
#include "../text.hpp"

auto SOUND::VIEWS::KINDS::fresh(Whole kind) -> String {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  for (Whole count = 1;; ++count) {
    const String said =
      std::format("{} {}", TEXT::get(KIND::shown(kind)), count);
    if (std::ranges::find(stocks, said, &Stock::name) == stocks.end())
      return said;
  }
}
