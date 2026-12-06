// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"

namespace {
using namespace SOUND;
using Edge = AUDIO::PLUGIN::Event;

Whole stamp = 1;
Flag playing = false;
Float tempo = 0.0f;

}  // namespace

auto SOUND::RENDER::stated(const Pass &pass) -> Whole {
  const Flag rolls = pass.walk.start != NONE;
  if (rolls != ::playing || pass.walk.tempo != ::tempo || pass.jumped) ++::stamp;
  ::playing = rolls;
  ::tempo = pass.walk.tempo;
  return ::stamp;
}

void SOUND::RENDER::told(Wave &wave, Whole node, const Pass &pass) {
  const PLUGIN::Offer *offer = GRAPH::PLAN::offered(node);
  Whole *heard = GRAPH::PLAN::heard(node);
  if (offer == nullptr || !offer->clocked || heard == nullptr) return;
  const Flag rolls = pass.walk.start != NONE;
  if (*heard != pass.stated) {
    *heard = pass.stated;
    const Whole state =
      rolls ? PLUGIN::TRANSPORT::PLAYING : PLUGIN::TRANSPORT::STOPPED;
    wave.events.push_back({Edge::TRANSPORT, 0, state, pass.walk.tempo});
    wave.events.push_back(
      {Edge::TRANSPORT, 0, PLUGIN::TRANSPORT::POSITION, pass.walk.beats});
    wave.restored += 2;
  }
  if (!rolls || pass.walk.cut == 0) return;
  const Whole at = pass.walk.cut < pass.frames ? pass.walk.cut : pass.frames - 1;
  wave.events.push_back(
    {Edge::TRANSPORT, at, PLUGIN::TRANSPORT::POSITION, pass.walk.turned});
  ++wave.restored;
}
