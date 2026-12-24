// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.split.hpp"

namespace {
using namespace SOUND;

auto joined(Vector<Placement> into, const Vector<Placement> &from)
  -> Vector<Placement> {
  into.insert(into.end(), from.begin(), from.end());
  return into;
}

auto lifted(Vector<Placement> gone) -> Vector<Placement> {
  std::sort(gone.begin(), gone.end(), [](const auto &one, const auto &two) {
    return one.placement < two.placement;
  });
  for (Whole back = gone.size(); back > 0; --back)
    TIMELINE::lift(
      gone[back - 1].track, gone[back - 1].lane, gone[back - 1].placement);
  return gone;
}

auto placed(Vector<Placement> landing) -> Vector<Placement> {
  Vector<Placement> placed;
  for (Placement &one : landing) {
    one.placement =
      TIMELINE::place(INVENTORY::held(), one.track, one.lane, one.span);
    if (one.placement != NONE) placed.push_back(one);
  }
  return placed;
}

}  // namespace

auto SOUND::COMMANDS::SPLIT::lodged(
  const String &act, const String &said, const Vector<Placement> &landing,
  const Vector<Placement> &stood) -> Vector<Placement> {
  HISTORY::begin();
  HISTORY::said(said);
  const Yield yield = yielded(landing, stood);
  const Vector<Placement> gone = ::lifted(::joined(stood, yield.lifted));
  if (!gone.empty())
    HISTORY::record({.act = act, .verb = Edit::REMOVED, .placements = gone});
  const Vector<Placement> kept = ::placed(yield.kept);
  const Vector<Placement> placed = ::placed(landing);
  HISTORY::record({.act = act, .placements = ::joined(kept, placed)});
  HISTORY::end();
  return placed;
}
