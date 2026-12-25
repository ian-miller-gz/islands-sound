// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../journal.hpp"
#include "render.live.hpp"
#include "render.voice.internal.hpp"

namespace {
using namespace SOUND;
using GRAPH::ROUTES::Table;
using MIDI::Message;
using Event = AUDIO::PLUGIN::Event;

constexpr Whole STALE = 4;

Message messages[RENDER::LIVE::ROOM];
Whole drained = 0;

auto strikes(const Message &message) -> Flag {
  return message.kind == Message::NOTE_ON && message.second != 0;
}

auto stale(const Message &message) -> Flag {
  if (!::strikes(message) || message.arrived == MIDI::UNSTAMPED) return false;
  const Whole period = RENDER::VOICE::granted * RENDER::LOAD::NANO / RATE;
  return message.arrived + ::STALE * period < RENDER::VOICE::call.head;
}

auto tapped(const Message &lift) -> Flag {
  const auto strikes = [&](const Message &one) {
    return ::strikes(one) && !::stale(one) && one.first == lift.first &&
           one.channel == lift.channel && one.port == lift.port;
  };
  const Message *first = ::messages, *at = &lift;
  return std::any_of(first, at, strikes) &&
         std::none_of(at, first + ::drained, strikes);
}

void lifted(const Table &table, const Message &message, Whole frames) {
  if (RENDER::LIVE::hold(table, message)) return;
  RENDER::LIVE::route(
    table, message, Event::NOTE_OFF, frames, ::tapped(message));
}

void struck(const Table &table, const Message &message, Whole frames) {
  if (message.second == 0) return ::lifted(table, message, frames);
  RENDER::LIVE::release(table, message, frames);
  RENDER::LIVE::route(table, message, Event::NOTE_ON, frames, false);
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
  ::drained = MIDI::drain(::messages, ROOM);
  for (Whole at = 0; at < ::drained; ++at) {
    const Message &one = ::messages[at];
    JOURNAL::strike({one.arrived, one.kind, one.first, one.second});
    if (::stale(::messages[at])) continue;
    const auto kind =
      std::ranges::find(::KINDS, ::messages[at].kind, &Kind::kind);
    if (kind != std::end(::KINDS)) kind->take(table, ::messages[at], frames);
  }
}
