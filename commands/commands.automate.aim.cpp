// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.automate.hpp"

namespace {
using namespace SOUND;

void moved(Whole stock, Whole number) {
  if (stock >= INVENTORY::held().stocks.size()) return;
  const Vector<Turn> turns = INVENTORY::held().stocks[stock].turns;
  HISTORY::take(stock, INVENTORY::held().stocks[stock]);
  for (Whole row = turns.size(); row > 0; --row)
    INVENTORY::erase(stock, row - 1);
  for (Turn turn : turns) {
    turn.number = number;
    INVENTORY::turn(stock, turn);
  }
  HISTORY::wrote(
    COMMANDS::AUTOMATE::ACT, stock, INVENTORY::held().stocks[stock]);
}

void moved(const ARRANGEMENT::TRACK::Lane &lane, Whole number) {
  Vector<Whole> stocks;
  for (const Vector<ARRANGEMENT::TRACK::LANE::Clip> *run :
       {&lane.clips, &lane.outtakes})
    for (const ARRANGEMENT::TRACK::LANE::Clip &clip : *run)
      if (std::ranges::find(stocks, clip.stock) == stocks.end())
        stocks.push_back(clip.stock);
  for (const Whole stock : stocks) ::moved(stock, number);
}

auto held(Whole track, Whole lane) -> const ARRANGEMENT::TRACK::Lane * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return nullptr;
  const ARRANGEMENT::TRACK::Lane &row = tracks[track].lanes[lane];
  return row.kind == KIND::CONTROL ? &row : nullptr;
}

auto followed(const ARRANGEMENT::TRACK::Lane &lane, const Address &drives)
  -> Flag {
  return !drives.node.empty() && lane.name == COMMANDS::AUTOMATE::named(drives);
}

}  // namespace

auto SOUND::COMMANDS::AUTOMATE::mapped(
  Whole track, Whole lane, const String &node) -> Flag {
  const ARRANGEMENT::TRACK::Lane *row = ::held(track, lane);
  if (row == nullptr) return false;
  const String stood = row->map;
  if (stood == node || !TIMELINE::map(track, lane, node)) return false;
  HISTORY::record(
    {.act = ACT,
     .maps = {{.track = track, .lane = lane, .map = node, .stood = stood}}});
  return true;
}

auto SOUND::COMMANDS::AUTOMATE::aim(
  Whole track, Whole lane, const Address &address) -> Flag {
  const ARRANGEMENT::TRACK::Lane *row = ::held(track, lane);
  if (
    row == nullptr || GRAPH::vetted(address.node, address.parameter)[0] != '\0')
    return false;
  const Address drove = driven(track, lane);
  const Flag follows = ::followed(*row, drove);
  HISTORY::begin();
  if (!drove.node.empty()) {
    apart(track, lane);
    ::moved(*row, address.parameter);
  }
  mapped(track, lane, address.node);
  if (follows) COMMANDS::named(track, lane, named(address));
  HISTORY::act(ACT);
  HISTORY::end();
  return true;
}

auto SOUND::COMMANDS::AUTOMATE::loose(Whole track, Whole lane) -> Flag {
  const ARRANGEMENT::TRACK::Lane *row = ::held(track, lane);
  if (row == nullptr) return false;
  const Flag follows = ::followed(*row, driven(track, lane));
  HISTORY::begin();
  const Flag done = mapped(track, lane, String());
  if (done && follows)
    COMMANDS::named(
      track, lane,
      TIMELINE::stamped(TIMELINE::held().tracks[track], KIND::CONTROL));
  HISTORY::act(ACT);
  HISTORY::end();
  return done;
}
