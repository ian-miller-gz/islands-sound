// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../kind.hpp"
#include "../plugin.hpp"
#include "commands.automate.hpp"
#include "commands.change.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

void set(
  const SONG::Strip &strip, const Address &address, Float value,
  SONG::Laying &laying) {
  if (strip.stood && address.node == strip.root)
    return SONG::stated(
      laying.edit, HISTORY::WORD::DIAL,
      std::format("{} {}", address.node, address.parameter),
      std::format("{}", value));
  GRAPH::give(address.node, address.parameter, value);
  CONTROL::turn(address, value);
}

}  // namespace

void SOUND::COMMANDS::SONG::driven(
  Strip &strip, const Address &address, const Vector<Turn> &course,
  Laying &laying) {
  AUDIO::PLUGIN::Control described;
  if (
    course.empty() ||
    !GRAPH::INSTANCE::described(address.node, address.parameter, described))
    return;
  if (course.size() == 1)
    return ::set(strip, address, course.front().value, laying);
  const Whole lane = laned(strip, KIND::CONTROL);
  if (lane == NONE) return;
  Stock content{.kind = KIND::CONTROL};
  for (const Turn &turn : course)
    content.turns.push_back(
      {.at = laying.framed(turn.at),
       .number = address.parameter,
       .value = PLUGIN::placed(described, turn.value)});
  const String name = AUTOMATE::named(address);
  aimed(strip, lane, address.node, name, laying.edit);
  placed(strip, lane, name, content, laying);
}

void SOUND::COMMANDS::SONG::driven(
  Strip &strip, const String &node, STRING::Hot name,
  const Vector<Turn> &course, Laying &laying) {
  for (Whole row = 0; row < GRAPH::INSTANCE::parameters(node); ++row)
    if (GRAPH::INSTANCE::named(node, row) == name)
      return driven(strip, {.node = node, .parameter = row}, course, laying);
}
