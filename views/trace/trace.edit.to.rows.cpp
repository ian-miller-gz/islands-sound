// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../kind.hpp"
#include "trace.edit.to.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;
namespace TO = SOUND::VIEWS::TRACE::EDIT::TO;

auto grouped(const Vector<String> &takers) -> Vector<TO::Grouped> {
  Vector<TO::Grouped> rows;
  for (Whole channel = 0; channel < KIND::CHANNELS; ++channel) {
    TO::Grouped row = {.channel = channel};
    for (const String &node : takers)
      if (GRAPH::GET::group(node) == channel)
        row.holders.push_back(VIEWS::named(node));
    if (!row.holders.empty()) rows.push_back(row);
  }
  return rows;
}

auto taken(const Vector<GRAPH::Destination> &reached, const String &node)
  -> TO::Taker {
  TO::Taker row = {.node = node, .channel = GRAPH::GET::group(node)};
  for (const GRAPH::Destination &each : reached)
    if (each.node == node) {
      row.wired = each.wired;
      row.heard = each.heard;
    }
  return row;
}

auto wires(const TO::Aim &aim, const String &node) -> Vector<Wire> {
  Vector<Wire> joined;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == aim.root && wire.out == aim.lane && wire.to == node)
      joined.push_back(wire);
  return joined;
}

auto in(const String &node, Whole kind) -> Whole {
  const Vector<Port> &ins = GRAPH::held().nodes[GRAPH::at(node)].ins;
  for (Whole in = 0; in < ins.size(); ++in)
    if (ins[in].kind == kind) return in;
  return ins.size();
}

}  // namespace

auto SOUND::VIEWS::TRACE::EDIT::TO::aimed() -> Aim {
  const Sheet &held = sheet();
  const ARRANGEMENT::TRACK::Lane *lane = EDIT::held();
  return {
    .track = held.track,
    .lane = held.lane,
    .kind = lane->kind,
    .channel = lane->channel,
    .root = TIMELINE::held().tracks[held.track].root};
}

auto SOUND::VIEWS::TRACE::EDIT::TO::rows(const Aim &aim) -> Vector<Row> {
  const Vector<String> takers = GRAPH::takers(aim.root, aim.kind);
  const Vector<GRAPH::Destination> reached =
    GRAPH::destinations(aim.root, aim.lane);
  Vector<Row> rows;
  for (const Grouped &row : ::grouped(takers)) rows.push_back(row);
  for (const String &node : takers) rows.push_back(::taken(reached, node));
  return rows;
}

auto SOUND::VIEWS::TRACE::EDIT::TO::pressed(const Aim &aim, const Grouped &row)
  -> STRING::Hot {
  const Whole channel = aim.channel == row.channel ? NONE : row.channel;
  COMMANDS::channel(aim.track, aim.lane, spoken(channel));
  return "";
}

auto SOUND::VIEWS::TRACE::EDIT::TO::pressed(const Aim &aim, const Taker &row)
  -> STRING::Hot {
  if (!row.wired)
    return COMMANDS::joined(
      {aim.root, aim.lane, row.node, ::in(row.node, aim.kind)});
  COMMANDS::parted(::wires(aim, row.node));
  return "";
}
