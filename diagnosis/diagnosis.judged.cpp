// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLAYED = "why.track.played";

auto clear(const DIAGNOSIS::Cause &cause) -> Flag { return *cause.key == '\0'; }

}  // namespace

auto SOUND::DIAGNOSIS::voiced(Whole track) -> Vector<Voice> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<Voice> voices;
  for (Whole each = 0; each < tracks.size(); ++each)
    for (Whole lane = 0; lane < tracks[each].lanes.size(); ++lane)
      if (
        (track == NONE || track == each) && sounds(each, lane) &&
        !tracks[each].lanes[lane].clips.empty())
        voices.push_back({.track = each, .lane = lane});
  return voices;
}

auto SOUND::DIAGNOSIS::weighed(const Vector<Voice> &voices, Voice &heard)
  -> Cause {
  Cause first;
  for (Voice voice : voices) {
    const Cause cause = traced(voice);
    if (::clear(cause)) return heard = voice, Cause{};
    if (::clear(first)) first = cause;
  }
  return first;
}

auto SOUND::DIAGNOSIS::traced(Voice &voice) -> Cause {
  if (const Cause cause = sourced(voice); !::clear(cause)) return cause;
  if (const Cause cause = hushed(voice.track, voice.lane); !::clear(cause))
    return cause;
  const Whole root = GRAPH::at(TIMELINE::held().tracks[voice.track].root);
  const Whole goal = GRAPH::at(GRAPH::clock());
  if (root == NONE || goal == NONE) return {};
  const Cause cause = crossed({root, voice.lane}, goal, voice.span);
  return ::clear(cause) ? looped(voice) : cause;
}

auto SOUND::DIAGNOSIS::judged(const Subject &subject, Voice &voice) -> Cause {
  if (const Whole node = hub(subject); node != NONE) return fed(node, voice);
  const Whole track =
    subject.track == NONE ? entered(subject.node) : subject.track;
  if (track == NONE) return {};
  if (subject.lane != NONE) {
    voice = {
      .track = track, .lane = subject.lane, .placement = subject.placement};
    return traced(voice);
  }
  const Vector<Voice> voices = voiced(track);
  if (!voices.empty()) return weighed(voices, voice);
  return {
    .key = ::PLAYED,
    .said = {named(track)},
    .place = TRACK,
    .at = {.track = track}};
}
