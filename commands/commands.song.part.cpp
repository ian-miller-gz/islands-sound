// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

void channelled(
  const SONG::Strip &strip, Whole lane, Whole channel, Edit &edit) {
  const Whole now = channel % KIND::CHANNELS;
  if (strip.stood)
    return SONG::stated(
      edit, HISTORY::WORD::CHANNEL, std::format("{} {}", strip.track, lane),
      std::format("{}", now + 1));
  TIMELINE::channel(strip.track, lane, now);
  GRAPH::channel(strip.root, lane, now);
}

auto turned(const MIDIFILE::Part &part, const SONG::Laying &laying) -> Stock {
  Stock stock{.kind = KIND::CONTROL};
  for (Turn turn : part.turns) {
    if (
      turn.number == SONG::VOLUME || turn.number == SONG::PAN ||
      turn.number == SONG::EXPRESSION)
      continue;
    turn.at = laying.framed(turn.at);
    stock.turns.push_back(turn);
  }
  return stock;
}

auto chosen(const MIDIFILE::Part &part, const SONG::Laying &laying) -> Stock {
  Stock stock{.kind = KIND::PROGRAM};
  for (Choice choice : part.choices) {
    choice.at = laying.framed(choice.at);
    stock.choices.push_back(choice);
  }
  return stock;
}

}  // namespace

void SOUND::COMMANDS::SONG::written(
  Strip &strip, const MIDIFILE::Part &part, const String &name,
  Laying &laying) {
  const auto lay = [&](const Stock &content) {
    const Whole lane = laned(strip, content.kind);
    if (lane == NONE) return;
    ::channelled(strip, lane, part.channel, laying.edit);
    placed(strip, lane, name, content, laying);
  };
  lay({.kind = KIND::NOTES, .score = {part.notes}});
  if (const Stock turns = ::turned(part, laying); !turns.turns.empty())
    lay(turns);
  if (!part.choices.empty()) lay(::chosen(part, laying));
}
