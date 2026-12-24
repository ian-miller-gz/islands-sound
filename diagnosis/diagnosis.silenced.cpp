// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../score.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

constexpr STRING::Hot STOPS = "why.device.stops";
constexpr STRING::Hot DUMB = "why.device.dumb";
auto played(const DIAGNOSIS::Voice &voice) -> String {
  Whole low = NONE, high = 0;
  const Whole frames = voice.span.to - voice.span.from;
  for (const TIMELINE::Sounding &note : TIMELINE::roll(
         INVENTORY::held(), voice.span.from, frames, TRANSPORT::held().tempos,
         {TIMELINE::held().tracks[voice.track].root})) {
    if (note.lane != voice.lane) continue;
    low = std::min(low, note.pitch);
    high = std::max(high, note.pitch);
  }
  if (low == NONE) return {};
  const Key key = TRANSPORT::keyed(TRANSPORT::pulsed(voice.span.from));
  const String lowest = SCORE::named(key, low);
  if (low == high) return lowest;
  return std::format("{}–{}", lowest, SCORE::named(key, high));
}

}  // namespace

auto SOUND::DIAGNOSIS::silenced(const Node &node, const Voice &voice) -> Cause {
  Cause cause = {
    .key = ::STOPS,
    .said = {named(node)},
    .place = DEVICE,
    .at = {.track = entered(node.claim), .node = node.name}};
  if (takes(node)) return cause;
  const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips =
    TIMELINE::held().tracks[voice.track].lanes[voice.lane].clips;
  cause.key = ::DUMB;
  cause.said.push_back(
    TIMELINE::called(INVENTORY::held(), clips[voice.placement]));
  cause.said.push_back(::played(voice));
  return cause;
}
