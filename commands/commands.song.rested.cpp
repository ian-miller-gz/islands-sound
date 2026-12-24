// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../stage.hpp"
#include "commands.song.leaving.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

struct Nearest {
  STRING::Hot plug = "";
  Whole program = 0;
};

constexpr Nearest NEAREST[] = {
  {"tine", 4},     {"drawbar", 16},  {"pluck", 24}, {"ensemble", 48},
  {"polymod", 62}, {"supersaw", 81}, {"mono", 38},  {"choir", 52},
  {"vowel", 53},   {"operator", 5}};

auto begins(const MIDIFILE::Part &part, Whole number) -> Flag {
  return std::ranges::any_of(part.turns, [&](const Turn &turn) {
    return turn.at == 0 && turn.number == number;
  });
}

auto standing(const Address &address) -> Float {
  for (const Value &value : CONTROL::held())
    if (CONTROL::same(value.address, address)) return value.value;
  AUDIO::PLUGIN::Control described;
  GRAPH::INSTANCE::described(address.node, address.parameter, described);
  return described.resting;
}

void stood(MIDIFILE::Part &part, const String &root) {
  MIDIFILE::Part rest;
  for (Whole row = 0; row < STAGE::PARAMETERS; ++row) {
    const Address address{.node = root, .parameter = row};
    SONG::given(rest, address, 0, ::standing(address));
  }
  for (const Turn &turn : rest.turns)
    if (!::begins(part, turn.number))
      part.turns.insert(part.turns.begin(), turn);
}

}  // namespace

void SOUND::COMMANDS::SONG::rested(Leaving &leaving) {
  const String root = TIMELINE::held().tracks[leaving.track].root;
  Vector<Choice> &choices = leaving.part.choices;
  for (const Node &node : GRAPH::held().nodes) {
    if (node.claim != root || node.seat != Node::PLUGIN) continue;
    for (const ::Nearest &row : ::NEAREST)
      if (node.plugin == row.plug && choices.empty())
        choices.push_back({.program = row.program});
  }
  ::stood(leaving.part, root);
}
