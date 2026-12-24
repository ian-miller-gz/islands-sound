// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../views.refusals.hpp"
#include "trace.edit.to.hpp"

namespace {
using namespace SOUND;

auto in(const String &node, Whole kind) -> Whole {
  const Vector<Port> &ins = GRAPH::held().nodes[GRAPH::at(node)].ins;
  for (Whole in = 0; in < ins.size(); ++in)
    if (ins[in].kind == kind) return in;
  return ins.size();
}

}  // namespace

auto SOUND::VIEWS::TRACE::EDIT::TO::pressed(const Aim &aim, const Grouped &row)
  -> String {
  sheet().channel = aim.channel == row.channel ? NONE : row.channel;
  return {};
}

auto SOUND::VIEWS::TRACE::EDIT::TO::pressed(const Aim &aim, const Taker &row)
  -> String {
  const Flag stands = !wires(aim, row.node).empty();
  if (!row.wired && !stands) {
    const STRING::Hot refused =
      GRAPH::refusal(aim.root, aim.lane, row.node, ::in(row.node, aim.kind));
    if (refused[0] != '\0') return VIEWS::REFUSALS::said(refused);
  }
  if (row.wired == stands)
    sheet().wired[row.node] = !stands;
  else
    sheet().wired.erase(row.node);
  return {};
}

void SOUND::VIEWS::TRACE::EDIT::rewired() {
  const TO::Aim aim = TO::aimed();
  for (const auto &[node, on] : sheet().wired)
    if (on) COMMANDS::joined({aim.root, aim.lane, node, ::in(node, aim.kind)});
  for (const auto &[node, on] : sheet().wired)
    if (!on) COMMANDS::parted(TO::wires(aim, node));
}
