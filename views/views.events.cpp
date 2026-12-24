// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../text.hpp"
#include "views.events.hpp"

namespace {
constexpr STRING::Hot UNREAD = "refused.event.unread";
constexpr STRING::Hot ELSEWHERE = "refused.event.elsewhere";
}  // namespace

auto SOUND::VIEWS::evented(Whole stock, Whole at, const String &text)
  -> String {
  if (COMMANDS::evented(stock, at, text).empty()) return {};
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  const Flag logic = stock < stocks.size() && stocks[stock].kind == KIND::LOGIC;
  return logic ? TEXT::fill(::UNREAD, text) : TEXT::get(::ELSEWHERE);
}

auto SOUND::VIEWS::unevented(Whole stock, Whole at) -> Flag {
  return COMMANDS::unevented(stock, at);
}
