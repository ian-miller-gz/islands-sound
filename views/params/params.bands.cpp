// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../graph.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;
using PLUGIN::PANEL::Panel;

struct Group {
  Panel panel;
  Vector<Whole> rows, runs;
};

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

void gather(Vector<Group> &groups, const RACK::Row &row, Whole at) {
  const Worn worn = ::worn(row);
  for (Group &group : groups)
    if (String(group.panel.title) == worn.panel.title) {
      group.rows.push_back(at);
      return group.runs.push_back(worn.run);
    }
  groups.push_back({worn.panel, {at}, {worn.run}});
}

auto broken(const Group &group, Whole from, Whole fit) -> Whole {
  Whole until = std::min(from + fit, group.rows.size());
  for (Whole at = from + 1; at < until; ++at)
    if (group.runs[at] == group.runs[at - 1] + 1) return at;
  return until;
}

auto fitted(Whole wanted, Whole abreast) -> Whole {
  Whole fit = wanted == 0 ? abreast : wanted;
  while (fit > abreast) fit /= 2;
  return std::max<Whole>(fit, 1);
}

void lay(Vector<RACK::Band> &bands, const Group &group, Whole abreast) {
  const Whole fit = ::fitted(group.panel.abreast, abreast);
  const Whole count = group.rows.size();
  for (Whole from = 0, until = 0; from < count; from = until) {
    until = ::broken(group, from, fit);
    bands.push_back(
      {.title = from == 0 ? group.panel.title : "",
       .dress = group.panel.dress,
       .opens = from == 0,
       .closes = until == count,
       .cells = {group.rows.begin() + from, group.rows.begin() + until}});
  }
}

void flush(Vector<RACK::Band> &bands, Vector<Group> &groups, Whole abreast) {
  for (const Group &group : groups) ::lay(bands, group, abreast);
  groups.clear();
}

}  // namespace

auto SOUND::VIEWS::RACK::bands(const Vector<Row> &wanted, Whole abreast)
  -> Vector<Band> {
  Vector<Band> bands;
  Vector<Group> groups;
  String node;
  for (Whole at = 0; at < wanted.size(); ++at) {
    const Row &row = wanted[at];
    if (head(row) || row.node != node) ::flush(bands, groups, abreast);
    node = row.node;
    if (head(row))
      bands.push_back({.cells = {at}});
    else
      ::gather(groups, row, at);
  }
  ::flush(bands, groups, abreast);
  return bands;
}
