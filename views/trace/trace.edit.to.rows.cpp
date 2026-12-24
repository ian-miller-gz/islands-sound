// SPDX-License-Identifier: AGPL-3.0-or-later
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

auto wired(const TO::Aim &aim, const String &node) -> Flag {
  const Map<String, Flag> &held = EDIT::sheet().wired;
  if (const auto found = held.find(node); found != held.end())
    return found->second;
  return !GRAPH::held().wires.empty() && !TO::wires(aim, node).empty();
}

auto taken(const TO::Aim &aim, const String &node) -> TO::Taker {
  TO::Taker row = {.node = node, .channel = GRAPH::GET::group(node)};
  row.wired = ::wired(aim, node);
  row.heard = !row.wired && row.channel != NONE && row.channel == aim.channel &&
              GRAPH::answers(GRAPH::held().nodes[GRAPH::at(node)]);
  return row;
}

}  // namespace

auto SOUND::VIEWS::TRACE::EDIT::TO::wires(const Aim &aim, const String &node)
  -> Vector<Wire> {
  Vector<Wire> joined;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == aim.root && wire.out == aim.lane && wire.to == node)
      joined.push_back(wire);
  return joined;
}

auto SOUND::VIEWS::TRACE::EDIT::TO::aimed() -> Aim {
  const Sheet &held = sheet();
  const ARRANGEMENT::TRACK::Lane *lane = EDIT::held();
  return {
    .track = held.track,
    .lane = held.lane,
    .kind = lane->kind,
    .channel = held.channel,
    .root = TIMELINE::held().tracks[held.track].root};
}

auto SOUND::VIEWS::TRACE::EDIT::TO::rows(const Aim &aim) -> Vector<Row> {
  const Vector<String> takers = GRAPH::takers(aim.root, aim.kind);
  Vector<Row> rows;
  for (const Grouped &row : ::grouped(takers)) rows.push_back(row);
  for (const String &node : takers) rows.push_back(::taken(aim, node));
  return rows;
}
