// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "../kind.hpp"
#include "commands.change.hpp"
#include "commands.internal.hpp"

using namespace SOUND;

auto SOUND::COMMANDS::homed(
  const String &node, const String &page, Float across, Float down) -> Flag {
  return kept(
    {.word = HISTORY::WORD::HOME,
     .at = page.empty() ? node : node + " " + page,
     .now = std::format("{:g} {:g}", across, down)});
}

auto SOUND::COMMANDS::admitted(Whole track, Whole lane, Flag on) -> Flag {
  const Change change = {
    .word = HISTORY::WORD::ADMIT,
    .at = std::format("{} {}", track, lane),
    .now = on ? HISTORY::WORD::ON : HISTORY::WORD::OFF};
  const String stood = stated(change);
  if (stood.empty()) return false;
  return stood == change.now || kept(change);
}

auto SOUND::COMMANDS::recast(Whole track, Whole lane, Whole kind) -> Flag {
  const String at = std::format("{} {}", track, lane);
  Change channel = {.word = HISTORY::WORD::CHANNEL, .at = at};
  Change kinded = {
    .word = HISTORY::WORD::KIND, .at = at, .now = KIND::spoken(kind)};
  channel.stood = stated(channel);
  kinded.stood = stated(kinded);
  const Vector<Wire> wires = GRAPH::held().wires;
  if (!state(kinded, kinded.now)) return false;
  channel.now = stated(channel);
  HISTORY::record(
    {.act = kinded.word,
     .verb = Edit::CHANGED,
     .parted = severed(wires),
     .changes = {channel, kinded}});
  return true;
}

auto SOUND::COMMANDS::bypassed(const String &node, Whole out, Flag on)
  -> STRING::Hot {
  const Flag stood = GRAPH::bypassed(node, out);
  const STRING::Hot refused = GRAPH::bypass(node, out, on);
  if (refused[0] != '\0' || stood == on) return refused;
  HISTORY::record(
    {.act = HISTORY::WORD::BYPASS,
     .verb = Edit::CHANGED,
     .changes = {
       {.word = HISTORY::WORD::BYPASS,
        .at = std::format("{} {}", node, out),
        .now = on ? HISTORY::WORD::ON : HISTORY::WORD::OFF,
        .stood = stood ? HISTORY::WORD::ON : HISTORY::WORD::OFF}}});
  return "";
}
