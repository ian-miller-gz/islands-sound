// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../kind.hpp"
#include "../plugin.hpp"
#include "../render.hpp"
#include "../transport.hpp"
#include "commands.automate.hpp"
#include "commands.song.leaving.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr Whole TOP = 127;

auto scaled(const String &node, Whole parameter, Float value) -> Float {
  AUDIO::PLUGIN::Control described;
  if (!GRAPH::INSTANCE::described(node, parameter, described)) return value;
  return PLUGIN::scaled(described, value);
}

auto takes(
  const SONG::Leaving &leaving, const TIMELINE::Sent &turn, Whole parts)
  -> Flag {
  if (leaving.track != turn.track) return false;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[turn.track].lanes;
  return parts == 1 || lanes[leaving.lane].channel == lanes[turn.lane].channel;
}

void driven(
  Vector<SONG::Leaving> &parts, const TIMELINE::Sent &turn, const String &node,
  Whole at) {
  if (TIMELINE::muted(turn.track, turn.lane)) return;
  const Whole track = COMMANDS::AUTOMATE::holder(node);
  const Float value = ::scaled(node, turn.number, turn.value);
  for (SONG::Leaving &leaving : parts)
    if (leaving.track == track)
      SONG::given(
        leaving.part, {.node = node, .parameter = turn.number}, at, value);
}

void sent(MIDIFILE::Part &part, const TIMELINE::Sent &turn, Whole at) {
  if (turn.kind == KIND::PROGRAM)
    part.choices.push_back({.at = at, .program = turn.number});
  else if (turn.number <= ::TOP)
    SONG::kept(
      part.turns,
      {.at = at, .number = turn.number, .value = std::round(turn.value)});
}

}  // namespace

void SOUND::COMMANDS::SONG::governed(
  Vector<Leaving> &parts, const Vector<TIMELINE::Sent> &turns) {
  for (const TIMELINE::Sent &turn : turns) {
    const Whole at = TRANSPORT::pulsed(turn.at);
    const String node = RENDER::governs(turn.track, turn.lane);
    if (turn.kind == KIND::CONTROL && !node.empty()) {
      ::driven(parts, turn, node, at);
      continue;
    }
    const auto count = std::ranges::count(parts, turn.track, &Leaving::track);
    for (Leaving &leaving : parts)
      if (::takes(leaving, turn, Whole(count))) ::sent(leaving.part, turn, at);
  }
}
