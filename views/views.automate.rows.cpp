// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../graph.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.automate.pick.hpp"

namespace {
using namespace SOUND;
using VIEWS::AUTOMATE::Row;

constexpr STRING::Hot TRACK = "automate.track", RAW = "automate.raw";
constexpr STRING::Hot MARK = "✓ ", BARE = "   ";

void add(
  Vector<Row> &rows, const String &node, const String &head,
  const Address &drives) {
  rows.push_back({.text = head, .head = true});
  for (Whole at = 0; at < GRAPH::INSTANCE::parameters(node); ++at) {
    const Flag on = drives.node == node && drives.parameter == at;
    rows.push_back(
      {.text = (on ? ::MARK : ::BARE) + GRAPH::INSTANCE::named(node, at),
       .address = {.node = node, .parameter = at}});
  }
}

}  // namespace

auto SOUND::VIEWS::AUTOMATE::listed(Whole track, Whole lane) -> Vector<Row> {
  const String root = TIMELINE::held().tracks[track].root;
  const Address drives = COMMANDS::AUTOMATE::driven(track, lane);
  Vector<Row> rows;
  if (GRAPH::rooted(root)) ::add(rows, root, TEXT::get(::TRACK), drives);
  for (const String &node : COMMANDS::AUTOMATE::devices(root))
    if (GRAPH::INSTANCE::parameters(node) > 0) ::add(rows, node, node, drives);
  const Flag raw = TIMELINE::held().tracks[track].lanes[lane].map.empty() &&
                   drives.node.empty();
  rows.push_back({.text = (raw ? ::MARK : ::BARE) + TEXT::get(::RAW)});
  return rows;
}
