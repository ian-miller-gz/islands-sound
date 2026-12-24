// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "commands.automate.hpp"
#include "commands.landed.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;
using COMMANDS::RIDE::Ridden;

auto known(const Address &address, Ridden &ridden) -> Flag {
  if (GRAPH::vetted(address.node, address.parameter)[0] != '\0') return false;
  ridden = {
    .address = address,
    .track = COMMANDS::AUTOMATE::holder(address.node),
    .name = COMMANDS::AUTOMATE::named(address)};
  return ridden.track != NONE &&
         GRAPH::INSTANCE::described(
           address.node, address.parameter, ridden.control);
}

}  // namespace

void SOUND::COMMANDS::LANDED::ridden(CONTROL::Take &take) {
  Vector<Address> seen;
  for (const CONTROL::Turned &move : take.turned) {
    const auto same = [&](const Address &one) {
      return CONTROL::same(one, move.address);
    };
    if (std::ranges::any_of(seen, same)) continue;
    seen.push_back(move.address);
    Ridden ridden;
    if (!::known(move.address, ridden)) continue;
    ridden.strokes = RIDE::strokes(take, ridden);
    RIDE::laid(ridden);
  }
}
