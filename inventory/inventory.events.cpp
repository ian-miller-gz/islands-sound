// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "inventory.events.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;

auto logic(Whole index) -> Stock * {
  Inventory &pool = INVENTORY::standing();
  if (index >= pool.stocks.size()) return nullptr;
  Stock &stock = pool.stocks[index];
  return stock.kind == KIND::LOGIC ? &stock : nullptr;
}

auto found(Vector<Event> &events, Whole at) -> Vector<Event>::iterator {
  return std::lower_bound(
    events.begin(), events.end(), at,
    [](const Event &one, Whole place) { return one.at < place; });
}

}  // namespace

auto SOUND::INVENTORY::cue(Whole stock, const Event &event) -> Flag {
  Stock *held = ::logic(stock);
  if (held == nullptr) return false;
  const auto place = ::found(held->events, event.at);
  if (place != held->events.end() && place->at == event.at)
    *place = event;
  else
    held->events.insert(place, event);
  stir(stock);
  return true;
}

auto SOUND::INVENTORY::uncue(Whole stock, Whole at) -> Flag {
  Stock *held = ::logic(stock);
  if (held == nullptr) return false;
  const auto place = ::found(held->events, at);
  if (place == held->events.end() || place->at != at) return false;
  held->events.erase(place);
  stir(stock);
  return true;
}

auto SOUND::INVENTORY::cued(Whole stock, Whole at) -> const Event * {
  Stock *held = ::logic(stock);
  if (held == nullptr) return nullptr;
  const auto place = ::found(held->events, at);
  return place != held->events.end() && place->at == at ? &*place : nullptr;
}
