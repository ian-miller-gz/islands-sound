// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../stage.hpp"
#include "commands.song.leaving.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr STRING::Hot DRUMS[] = {
  "kit", "machine", "rhythm", "pads", "percussive"};

}  // namespace

auto SOUND::COMMANDS::SONG::drummed(const String &plug) -> Flag {
  return std::ranges::contains(::DRUMS, plug);
}

void SOUND::COMMANDS::SONG::kept(Vector<Turn> &turns, const Turn &turn) {
  for (Whole row = turns.size(); row > 0; --row) {
    if (turns[row - 1].number != turn.number) continue;
    if (turns[row - 1].value == turn.value) return;
    if (turns[row - 1].at != turn.at) break;
    turns[row - 1].value = turn.value;
    return;
  }
  turns.push_back(turn);
}

void SOUND::COMMANDS::SONG::given(
  MIDIFILE::Part &part, const Address &address, Whole at, Float value) {
  const Whole node = GRAPH::at(address.node);
  if (node == NONE) return;
  if (GRAPH::rooted(address.node)) {
    const Flag volume = address.parameter == STAGE::VOLUME;
    return kept(
      part.turns,
      {.at = at,
       .number = volume ? VOLUME : PAN,
       .value = std::round(volume ? volumed(value) : centred(value))});
  }
  const String name = GRAPH::INSTANCE::named(address.node, address.parameter);
  if (name == BEND && !drummed(GRAPH::held().nodes[node].plugin))
    kept(part.bends, {.at = at, .value = value});
}
