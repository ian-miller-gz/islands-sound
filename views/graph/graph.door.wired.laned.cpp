// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "graph.door.wired.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;

auto steered(const VIEWS::ATTENTION::Mark &mark, const Node &root) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return mark.track < tracks.size() && tracks[mark.track].root == root.name;
}

}  // namespace

auto SOUND::VIEWS::WIRED::laned(const Node &root, Whole kind) -> Whole {
  const ATTENTION::Mark mark = marked();
  if (
    KIND::channelled(kind) && mark.kind == kind && ::steered(mark, root) &&
    mark.lane < root.outs.size() && root.outs[mark.lane].kind == kind)
    return mark.lane;
  return first(root.outs, kind);
}
