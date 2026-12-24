// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../timeline.hpp"
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;
using DIAGNOSIS::Cause;
using DIAGNOSIS::Voice;

constexpr STRING::Hot BARE = "why.lane.bare";
constexpr STRING::Hot EMPTY = "why.clip.empty";
constexpr STRING::Hot OUTSIDE = "why.clip.outside";

auto written(Voice &voice, const Clip &clip, const Score &score) -> Cause {
  if (score.notes.empty()) return DIAGNOSIS::clipped(voice, ::EMPTY, clip);
  const String &root = TIMELINE::held().tracks[voice.track].root;
  for (const TIMELINE::Sounding &note : TIMELINE::roll(
         INVENTORY::held(), clip.at, clip.frames, TRANSPORT::held().tempos,
         {root}))
    if (note.track == voice.track && note.lane == voice.lane) {
      voice.span = {.from = note.at, .to = clip.at + clip.frames};
      return {};
    }
  return DIAGNOSIS::clipped(voice, ::OUTSIDE, clip);
}

auto held(Voice &voice, const Clip &clip) -> Cause {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (clip.stock >= stocks.size())
    return DIAGNOSIS::clipped(voice, ::EMPTY, clip);
  const Stock &stock = stocks[clip.stock];
  if (stock.kind != KIND::AUDIO) return ::written(voice, clip, stock.score);
  return DIAGNOSIS::recorded(voice, clip, stock.take);
}

auto ordered(const Vector<Clip> &clips) -> Vector<Whole> {
  Vector<Whole> order(clips.size());
  for (Whole clip = 0; clip < order.size(); ++clip) order[clip] = clip;
  const Whole mark = TRANSPORT::mark();
  std::ranges::stable_sort(order, {}, [&](Whole clip) {
    const Whole ends = clips[clip].at + clips[clip].frames;
    return std::pair{ends <= mark, clips[clip].at};
  });
  return order;
}

}  // namespace

auto SOUND::DIAGNOSIS::sourced(Voice &voice) -> Cause {
  const Vector<Clip> &clips =
    TIMELINE::held().tracks[voice.track].lanes[voice.lane].clips;
  if (voice.placement < clips.size())
    return ::held(voice, clips[voice.placement]);
  if (clips.empty())
    return {
      .key = ::BARE,
      .said = {named(voice.track, voice.lane), named(voice.track)},
      .place = TRACK,
      .at = {voice.track, voice.lane, NONE, {}}};
  Cause first;
  for (const Whole clip : ::ordered(clips)) {
    voice.placement = clip;
    const Cause cause = ::held(voice, clips[clip]);
    if (*cause.key == '\0') return {};
    if (*first.key == '\0') first = cause;
  }
  return first;
}
