// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.automate.hpp"

#include "../commands.hpp"
#include "../graph.hpp"
#include "arranger/arranger.face.hpp"
#include "lane/lane.scope.hpp"
#include "signals/signals.face.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TRACKS = "tracks.rows";

}  // namespace

auto SOUND::VIEWS::AUTOMATE::standing(const Address &address) -> Flag {
  return !address.node.empty() &&
         COMMANDS::AUTOMATE::standing(address).lane != NONE;
}

auto SOUND::VIEWS::AUTOMATE::offered(const Address &address) -> Flag {
  AUDIO::PLUGIN::Control described;
  return COMMANDS::AUTOMATE::holder(address.node) != NONE &&
         GRAPH::INSTANCE::described(
           address.node, address.parameter, described) &&
         !standing(address);
}

void SOUND::VIEWS::AUTOMATE::open(const Address &address) {
  const COMMANDS::AUTOMATE::Seat seat = COMMANDS::AUTOMATE::make(address);
  if (seat.lane == NONE) return;
  GUI::set(WINDOWS::face(), ::TRACKS, GUI::Cursor{seat.track});
  if (!ARRANGER::edit(seat.track, seat.lane)) return;
  LANE::scope(LANE::faced(LANE::marked()), seat.placement);
  SIGNALS::number(address.parameter);
}
