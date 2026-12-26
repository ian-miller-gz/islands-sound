// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "render.live.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Table;
using MIDI::Message;
using Event = AUDIO::PLUGIN::Event;

Message held[CONTROL::PITCHES];
Whole holding = 0;
Flag sustained = false;

Message pressed;

auto found(const Message &message) -> Whole {
  for (Whole at = 0; at < ::holding; ++at)
    if (
      ::held[at].port == message.port &&
      ::held[at].channel == message.channel &&
      ::held[at].first == message.first)
      return at;
  return NONE;
}

auto routed(const Table &table, const Message &message, Flag pedal) -> Flag {
  for (Whole row = 0; row < table.size; ++row)
    if (
      RENDER::LIVE::admitted(table.routes[row], message) &&
      (!pedal || table.routes[row].sustains))
      return true;
  return false;
}

void sent(const Table &table, Whole at, Whole arrived, Whole frames) {
  Message off = ::held[at];
  off.arrived = arrived;
  RENDER::LIVE::route(table, off, Event::NOTE_OFF, frames);
}

}  // namespace

auto SOUND::RENDER::LIVE::hold(const Table &table, const Message &message)
  -> Flag {
  if (!::sustained || !::routed(table, message, false)) return false;
  const Whole at = ::found(message);
  if (at != NONE) ::held[at] = ::held[--::holding];
  if (::holding == CONTROL::PITCHES) return false;
  ::held[::holding++] = message;
  return true;
}

void SOUND::RENDER::LIVE::release(
  const Table &table, const Message &message, Whole frames) {
  const Whole at = ::found(message);
  if (at == NONE) return;
  ::sent(table, at, message.arrived, frames);
  ::held[at] = ::held[--::holding];
}

void SOUND::RENDER::LIVE::raised(
  const Table &table, Whole arrived, Whole frames) {
  ::sustained = false;
  for (Whole at = 0; at < ::holding; ++at) ::sent(table, at, arrived, frames);
  ::holding = 0;
}

void SOUND::RENDER::LIVE::pedal(
  const Table &table, const Message &message, Whole frames) {
  const Flag down = message.second >= CONTROL::HALF;
  const Flag own =
    message.port == ::pressed.port && message.channel == ::pressed.channel;
  if (!::routed(table, message, true) && (down || !own)) return;
  if (!down) return raised(table, message.arrived, frames);
  ::sustained = true;
  ::pressed = message;
}
