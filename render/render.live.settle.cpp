// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.live.hpp"
#include "render.placed.hpp"
#include "render.tapped.hpp"

namespace {
using namespace SOUND;
using RENDER::LIVE::Entry;

auto lift(const RENDER::LIVE::List &list, const Entry &entry) -> Whole {
  return RENDER::lift(list.entries, list.size, [&](const Entry &one) {
    return one.stand == entry.stand && one.out == entry.out &&
           one.edge.index == entry.edge.index &&
           one.edge.channel == entry.edge.channel;
  });
}

}  // namespace

void SOUND::RENDER::LIVE::settle(List &list, Whole frames) {
  for (Whole at = 0; at < list.size; ++at) {
    Entry &entry = list.entries[at];
    const Whole lift = ::lift(list, entry);
    if (lift != NONE) entry.edge.offset = tapped(at, lift, frames);
    if (entry.leads) noted(entry.edge, entry.edge.offset);
  }
}
