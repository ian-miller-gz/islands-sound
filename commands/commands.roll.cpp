// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"

namespace {
using namespace SOUND;

void cleared() {
  for (const Node &node : GRAPH::held().nodes) GRAPH::clear(node.name);
}

void fed(const Vector<TIMELINE::Sounding> &run, Whole from) {
  for (const TIMELINE::Sounding &note : run)
    GRAPH::develop(
      note.root, note.lane, note.at - from, note.pitch, note.velocity,
      note.length);
}

void fed(const Vector<TIMELINE::Laid> &run) {
  for (const TIMELINE::Laid &stretch : run)
    GRAPH::develop(stretch.root, stretch.lane, stretch.at, stretch.excerpts);
}

void fed(const Vector<TIMELINE::Sent> &run, Whole from) {
  for (const TIMELINE::Sent &edge : run)
    GRAPH::develop(edge.root, edge.lane, RENDER::edged(edge, edge.at - from));
}

void fed(const Vector<TIMELINE::Dialled> &run, Whole from) {
  for (const TIMELINE::Dialled &turn : run)
    GRAPH::dial(
      turn.address.node, turn.at - from, turn.address.parameter, turn.value);
}

void sent(SHELL::Session &session, const Vector<TIMELINE::Sent> &run) {
  if (run.empty()) return;
  Whole controls = 0;
  for (const TIMELINE::Sent &edge : run)
    controls += edge.kind == KIND::CONTROL ? 1 : 0;
  session.print(std::format(
    "sent {} controls {} programs", controls, run.size() - controls));
}

void sounded(SHELL::Session &session, const Vector<TIMELINE::Sounding> &run) {
  for (const TIMELINE::Sounding &note : run)
    session.print(std::format(
      "sounding track {} root {} at {} pitch {} velocity {:.3f} for {}",
      note.track, note.root, note.at, note.pitch, note.velocity, note.length));
}

void stretched(
  SHELL::Session &session, Whole from, const Vector<TIMELINE::Laid> &run) {
  for (const TIMELINE::Laid &stretch : run)
    session.print(std::format(
      "laid track {} root {} at {} for {} frames", stretch.track, stretch.root,
      stretch.at + from, stretch.frames));
}

auto wanted(SHELL::Session &session) -> Whole {
  if (session.arguments.size() < 2)
    session.print("roll <frames>");
  else if (COMMANDS::numbered(session, 1))
    return COMMANDS::counted(session.arguments[1]);
  return NONE;
}

}  // namespace

void SOUND::COMMANDS::roll(SHELL::Session &session) {
  const Whole frames = ::wanted(session);
  if (frames == NONE) return;
  const Whole from = TRANSPORT::marker().position;
  ::cleared();
  const Vector<TIMELINE::Sounding> run = TIMELINE::roll(
    INVENTORY::held(), from, frames, TRANSPORT::held().tempos, {});
  const Vector<TIMELINE::Laid> laid =
    TIMELINE::lay(INVENTORY::held(), from, frames, {});
  const Vector<TIMELINE::Dialled> turns =
    TIMELINE::dial(INVENTORY::held(), from, frames, RENDER::BLOCK, {});
  const Vector<TIMELINE::Sent> edges =
    RENDER::sent(INVENTORY::held(), from, frames, {});
  ::fed(run, from);
  ::fed(laid);
  ::fed(edges, from);
  ::fed(turns, from);
  GRAPH::sort();
  session.print(std::format(
    "rolled {} notes {} stretches {} turns from {} for {} at {:.3f} BPM",
    run.size(), laid.size(), turns.size(), from, frames, TRANSPORT::paced()));
  ::sent(session, edges);
  ::sounded(session, run);
  ::stretched(session, from, laid);
}
