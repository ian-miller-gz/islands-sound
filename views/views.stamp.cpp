// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.stamp.hpp"

#include "../commands.hpp"
#include "../graph.hpp"
#include "../inventory.hpp"
#include "views.attention.hpp"

auto SOUND::VIEWS::stamped() -> Stamp {
  return {
    COMMANDS::moved() + INVENTORY::landed(), GRAPH::counted(),
    ATTENTION::cleared()};
}
