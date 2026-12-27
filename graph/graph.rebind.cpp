// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/audio.hpp>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INPUT = "input";

void bound(Whole row) {
  const Node &node = GRAPH::held().nodes[row];
  if (node.clock || node.device.empty()) return;
  GRAPH::Stand &stand = GRAPH::stand(row);
  if (stand.instance == nullptr || stand.offer == nullptr) return;
  if (stand.offer->bind == nullptr) return;
  stand.lacking = !stand.offer->bind(stand.instance, node.device, node.lane);
}

auto listed(const auto &rows, const String &device) -> Flag {
  return std::ranges::any_of(
    rows, [&](const auto &row) { return row.name == device; });
}

auto opens(const Node &node) -> Flag {
  if (node.plugin == ::INPUT) {
    if (!::listed(AUDIO::INPUT::GET::devices(), node.device)) return false;
    const auto trial = AUDIO::INPUT::create(RATE, CHANNELS, node.device);
    AUDIO::INPUT::remove(trial);
    return trial != AUDIO::INPUT::NONE;
  }
  if (!::listed(AUDIO::OUTPUT::GET::devices(), node.device)) return false;
  const auto trial = AUDIO::OUTPUT::create(RATE, CHANNELS, node.device);
  AUDIO::OUTPUT::remove(trial);
  return trial != AUDIO::OUTPUT::NONE;
}

}  // namespace

void SOUND::GRAPH::rebind() {
  for (Whole row = 0; row < held().nodes.size(); ++row) ::bound(row);
}

auto SOUND::GRAPH::returned() -> Flag {
  for (Whole row = 0; row < held().nodes.size(); ++row)
    if (stand(row).lacking && ::opens(held().nodes[row])) return true;
  return false;
}

void SOUND::GRAPH::regain() {
  for (Whole row = 0; row < held().nodes.size(); ++row)
    if (stand(row).lacking) ::bound(row);
}
