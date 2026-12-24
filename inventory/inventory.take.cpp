// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "inventory.internal.hpp"

auto SOUND::INVENTORY::take(Whole stock, const String &path) -> STRING::Hot {
  Inventory &pool = standing();
  if (stock >= pool.stocks.size()) return "no such stock";
  if (pool.stocks[stock].kind != KIND::AUDIO) return "stock carries no take";
  Take take = {.path = path, .lanes = {}};
  const STRING::Hot why = opened(path, take);
  if (why[0] != '\0') return why;
  pool.stocks[stock].take = std::move(take);
  stir(stock);
  return "";
}

auto SOUND::INVENTORY::bring(
  const String &name, const String &path, Whole &stock) -> STRING::Hot {
  Take take = {.path = path, .lanes = {}};
  const STRING::Hot why = opened(path, take);
  if (why[0] != '\0') return why;
  stock = add(name, KIND::AUDIO);
  if (stock == NONE) return "stock carries no take";
  standing().stocks[stock].take = std::move(take);
  stir(stock);
  return "";
}

auto SOUND::INVENTORY::take(Whole stock, Samples lanes) -> STRING::Hot {
  Inventory &pool = standing();
  if (stock >= pool.stocks.size()) return "no such stock";
  if (pool.stocks[stock].kind != KIND::AUDIO) return "stock carries no take";
  if (lanes.empty() || lanes[0].empty()) return "no frames";
  pool.stocks[stock].take = {.path = {}, .lanes = std::move(lanes)};
  stir(stock);
  return "";
}
