// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <map>
#include <utility>

#include "../kind.hpp"
#include "../transport.hpp"
#include "commands.song.leaving.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

auto struck(const String &root) -> Flag {
  for (const Node &node : GRAPH::held().nodes)
    if (
      node.claim == root && node.seat == Node::PLUGIN &&
      SONG::drummed(node.plugin))
      return true;
  return false;
}

auto named(const ARRANGEMENT::Track &track, Whole lane) -> String {
  const auto notes = std::ranges::count(
    track.lanes, Whole{KIND::NOTES}, &ARRANGEMENT::TRACK::Lane::kind);
  return notes > 1 ? track.name + " " + track.lanes[lane].name : track.name;
}

auto founded(Whole track, Whole lane) -> SONG::Leaving {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  SONG::Leaving leaving{
    .track = track, .lane = lane, .drums = ::struck(held.root), .part = {}};
  leaving.muted = held.muted || held.lanes[lane].muted;
  leaving.part.name = ::named(held, lane);
  leaving.part.channel = held.lanes[lane].channel;
  return leaving;
}

auto written(const TIMELINE::Sounding &note, const Force &force) -> Note {
  const Whole at = TRANSPORT::pulsed(note.at);
  return {
    .pitch = note.pitch,
    .at = at,
    .length = std::max(TRANSPORT::pulsed(note.at + note.length), at + 1) - at,
    .velocity = SCORE::forced(force, note.velocity)};
}

auto next(const Vector<Whole> &taken) -> Whole {
  Whole channel = 0;
  while (channel % KIND::CHANNELS == MIDIFILE::DRUMS ||
         std::ranges::contains(taken, channel))
    ++channel;
  return channel;
}

auto stands(const SONG::Leaving &leaving, const Vector<Whole> &taken) -> Flag {
  const Whole channel = leaving.part.channel;
  if (channel >= KIND::CHANNELS || std::ranges::contains(taken, channel))
    return false;
  return leaving.drums == (channel == MIDIFILE::DRUMS);
}

}  // namespace

auto SOUND::COMMANDS::SONG::leaving(const Vector<TIMELINE::Sounding> &notes)
  -> Vector<Leaving> {
  std::map<std::pair<Whole, Whole>, Leaving> parts;
  for (const TIMELINE::Sounding &note : notes) {
    const auto [seat, fresh] = parts.try_emplace({note.track, note.lane});
    if (fresh) seat->second = ::founded(note.track, note.lane);
    const ARRANGEMENT::Track &track = TIMELINE::held().tracks[note.track];
    seat->second.part.notes.push_back(
      ::written(note, track.lanes[note.lane].force));
  }
  Vector<Leaving> run;
  for (auto &[seat, leaving] : parts) run.push_back(std::move(leaving));
  return run;
}

void SOUND::COMMANDS::SONG::channelled(Vector<Leaving> &parts) {
  Vector<Whole> taken;
  Vector<Leaving *> waiting;
  for (Leaving &leaving : parts) {
    if (leaving.drums) leaving.part.channel = MIDIFILE::DRUMS;
    if (leaving.drums || ::stands(leaving, taken))
      taken.push_back(leaving.part.channel);
    else
      waiting.push_back(&leaving);
  }
  for (Leaving *leaving : waiting) {
    leaving->part.channel = ::next(taken);
    taken.push_back(leaving->part.channel);
  }
}
