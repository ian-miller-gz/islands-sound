// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>

#include "../control.hpp"
#include "../journal.hpp"
#include "render.live.hpp"
#include "render.voice.internal.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Table;
using MIDI::Message;
using Event = AUDIO::PLUGIN::Event;

constexpr Whole STALE =
  std::chrono::nanoseconds{std::chrono::milliseconds{250}}.count();

Message messages[RENDER::LIVE::ROOM];

auto strikes(const Message &message) -> Flag {
  return message.kind == Message::NOTE_ON && message.second != 0;
}

auto stale(const Message &message) -> Flag {
  if (!::strikes(message) || message.arrived == MIDI::UNSTAMPED) return false;
  return message.arrived + ::STALE < RENDER::VOICE::call.head;
}

void lifted(const Table &table, const Message &message, Whole frames) {
  if (RENDER::LIVE::hold(table, message)) return;
  RENDER::LIVE::route(table, message, Event::NOTE_OFF, frames);
}

void struck(const Table &table, const Message &message, Whole frames) {
  if (message.second == 0) return ::lifted(table, message, frames);
  RENDER::LIVE::release(table, message, frames);
  RENDER::LIVE::route(table, message, Event::NOTE_ON, frames);
}

void pedalled(const Table &table, const Message &message, Whole frames) {
  if (message.first == CONTROL::PEDAL)
    RENDER::LIVE::pedal(table, message, frames);
}

struct Kind {
  Whole kind;
  void (*take)(const Table &, const Message &, Whole);
};

const Kind KINDS[] = {
  {Message::NOTE_ON, ::struck},
  {Message::NOTE_OFF, ::lifted},
  {Message::CONTROL, ::pedalled}};

}  // namespace

void SOUND::RENDER::LIVE::drain(Whole frames) {
  const Table &table = GRAPH::played().routes;
  const Whole drained = MIDI::drain(::messages, ROOM);
  for (Whole at = 0; at < drained; ++at) {
    const Message &one = ::messages[at];
    JOURNAL::strike({one.arrived, one.kind, one.first, one.second});
    if (::stale(::messages[at])) continue;
    const auto kind =
      std::ranges::find(::KINDS, ::messages[at].kind, &Kind::kind);
    if (kind != std::end(::KINDS)) kind->take(table, ::messages[at], frames);
  }
  caught(table, drained, frames);
  settle(frames);
}
