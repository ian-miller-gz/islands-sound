// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../graph.hpp"
#include "params.bands.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;
using PLUGIN::PANEL::Panel;
using RACK::Group;

struct Worn {
  Panel panel = PLUGIN::PANEL::PLAIN;
  Whole run = NONE;
};

auto worn(const RACK::Row &row) -> Worn {
  const PLUGIN::Offer *offer = GRAPH::offered(row.node);
  if (offer == nullptr) return {};
  Whole past = 0;
  for (Whole run = 0; run < offer->panels.size(); ++run)
    if (row.parameter < (past += offer->panels[run].rows))
      return {offer->panels[run].panel, run};
  return {};
}

auto seat(const Group &group, const RACK::Row &row, Whole at) -> Whole {
  const PLUGIN::Offer *offer = GRAPH::offered(row.node);
  if (offer == nullptr || row.parameter != offer->pace.follow)
    return group.rows.size();
  const Whole tempo = at - offer->pace.follow + offer->pace.tempo;
  const auto held = std::ranges::find(group.rows, tempo);
  if (held == group.rows.end()) return group.rows.size();
  return Whole(held - group.rows.begin()) + 1;
}

void join(Group &group, const RACK::Row &row, Whole at, Whole run) {
  const Whole seat = ::seat(group, row, at);
  const auto place = static_cast<Integer>(seat);
  const Flag last = seat == group.rows.size();
  group.runs.insert(
    group.runs.begin() + place, last ? run : group.runs[seat - 1]);
  group.rows.insert(group.rows.begin() + place, at);
}

}  // namespace

void SOUND::VIEWS::RACK::gather(
  Vector<Group> &groups, const Row &row, Whole at) {
  const Worn worn = ::worn(row);
  for (Group &group : groups)
    if (String(group.panel.title) == worn.panel.title)
      return ::join(group, row, at, worn.run);
  groups.push_back({worn.panel, {at}, {worn.run}});
}
