// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../graph.hpp"
#include "../timeline.hpp"
#include "commands.channel.hpp"
#include "commands.history.hpp"

namespace {
using namespace SOUND;

auto rooted(Whole track) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return {};
  const String &root = tracks[track].root;
  return GRAPH::rooted(root) ? root : String();
}

void stood(const Laning &one) {
  if (!TIMELINE::lane(one.track, one.lane, one.row)) return;
  CONTROL::reseat(one.track, one.lane, true);
  const String root = ::rooted(one.track);
  if (root.empty()) return;
  GRAPH::grow(root, one.port, one.lane);
  COMMANDS::mirror(one.track, root);
  if (one.admits) GRAPH::admit(root, one.lane, true);
}

void shed(const Laning &one) {
  const String root = ::rooted(one.track);
  if (!TIMELINE::unlane(one.track, one.lane)) return;
  CONTROL::reseat(one.track, one.lane, false);
  if (!root.empty()) GRAPH::shed(root, one.lane);
}

}  // namespace

void SOUND::COMMANDS::rowed(const Edit &edit, Flag standing) {
  if (standing) {
    for (const Row &one : edit.rows)
      if (TIMELINE::track(one.track, one.row)) CONTROL::reseat(one.track, true);
    for (const Laning &one : edit.lanes) ::stood(one);
    return;
  }
  for (Whole one = edit.lanes.size(); one > 0; --one)
    ::shed(edit.lanes[one - 1]);
  for (Whole one = edit.rows.size(); one > 0; --one)
    if (TIMELINE::drop(edit.rows[one - 1].track))
      CONTROL::reseat(edit.rows[one - 1].track, false);
}
