// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../kind.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;
using Event = AUDIO::PLUGIN::Event;

auto noted(const MIDI::Message &message) -> Event {
  const Flag on = message.kind == MIDI::Message::NOTE_ON && message.second > 0;
  const Float force = Float(message.second) / Float(CONTROL::LOUDEST);
  return {
    on ? Event::NOTE_ON : Event::NOTE_OFF, 0, message.first, on ? force : 0,
    message.channel};
}

auto turned(const MIDI::Message &message) -> Event {
  return {
    Event::CONTROLLER, 0, message.first,
    Float(message.second) / Float(CONTROL::LOUDEST), message.channel};
}

auto chosen(const MIDI::Message &message) -> Event {
  return {Event::PROGRAM, 0, message.first, 0, message.channel};
}

struct Row {
  Whole message, kind;
  auto (*edge)(const MIDI::Message &) -> Event;
};

const Row ROWS[] = {
  {MIDI::Message::NOTE_ON, KIND::NOTES, noted},
  {MIDI::Message::NOTE_OFF, KIND::NOTES, noted},
  {MIDI::Message::CONTROL, KIND::CONTROL, turned},
  {MIDI::Message::PROGRAM, KIND::PROGRAM, chosen}};

}  // namespace

auto SOUND::COMMANDS::edged(const MIDI::Message &message) -> Edged {
  const auto row = std::ranges::find(::ROWS, message.kind, &::Row::message);
  if (row == std::end(::ROWS)) return {};
  return {row->kind, row->edge(message)};
}
