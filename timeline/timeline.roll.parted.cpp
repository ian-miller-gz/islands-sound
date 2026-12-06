// SPDX-License-Identifier: AGPL-3.0-or-later
#include <map>
#include <tuple>

#include "timeline.internal.hpp"

void SOUND::TIMELINE::parted(Vector<Sounding> &run) {
  std::map<std::tuple<String, Whole, Whole>, Whole> last;
  for (Whole row = 0; row < run.size(); ++row) {
    const Sounding &now = run[row];
    const auto [seat, fresh] =
      last.try_emplace({now.root, now.lane, now.pitch}, row);
    if (fresh) continue;
    Sounding &before = run[seat->second];
    if (before.at + before.length > now.at) before.length = now.at - before.at;
    seat->second = row;
  }
}
