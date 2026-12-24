// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "piano.seams.hpp"
#include "piano.spans.hpp"

namespace {
using namespace SOUND;

auto length(Whole stock) -> Whole {
  const Inventory &pool = INVENTORY::held();
  return stock < pool.stocks.size() ? INVENTORY::length(pool.stocks[stock]) : 0;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SEAMS::lined(
  const ARRANGEMENT::TRACK::LANE::Clip &west,
  const ARRANGEMENT::TRACK::LANE::Clip &east) -> Flag {
  const Whole run = opened(west.at + west.frames) - opened(west.at);
  return ::length(west.stock) >= run || ::length(east.stock) == 0;
}
