// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "timeline.derive.hpp"
#include "timeline.doors.hpp"
#include "timeline.reading.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE;

struct Due {
  Flag unasked = true;
  DERIVE::Wait wait;
  auto operator<=>(const Due &) const = default;
};

auto due(Whole stock, Whole head) -> Due {
  Due turn = {.unasked = !DERIVE::awaited(stock), .wait = {}};
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
      for (const ARRANGEMENT::TRACK::LANE::Clip &clip : lane.clips)
        if (clip.stock == stock && lane.kind == KIND::AUDIO)
          turn.wait = std::min(turn.wait, DERIVE::waited(clip, head));
  return turn;
}

}  // namespace

auto SOUND::TIMELINE::READING::next(Whole head) -> String {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  Whole first = NONE;
  Due best;
  for (Whole stock = 0; stock < stocks.size(); ++stock) {
    if (!stocks[stock].take.unread) continue;
    const Due due = ::due(stock, head);
    if (first != NONE && !(due < best)) continue;
    first = stock;
    best = due;
  }
  return first == NONE ? String() : stocks[first].take.path;
}

auto SOUND::TIMELINE::READING::pending() -> Whole {
  return Whole(
    std::ranges::count_if(INVENTORY::held().stocks, [](const Stock &stock) {
      return stock.take.unread;
    }));
}

void SOUND::TIMELINE::READING::finish() {
  for (Whole stock = 0; stock < INVENTORY::held().stocks.size(); ++stock)
    need(stock);
}

auto SOUND::TIMELINE::READING::settled() -> Flag {
  if (DERIVE::deferred()) return pending() == 0;
  finish();
  return true;
}

auto SOUND::TIMELINE::READING::carried(Whole stock) -> Whole {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (stock >= stocks.size()) return 0;
  if (stocks[stock].take.rough) need(stock);
  return INVENTORY::carried(stocks[stock]);
}
