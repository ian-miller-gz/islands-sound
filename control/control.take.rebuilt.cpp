// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <sstream>
#include <utility>

#include "../kind.hpp"
#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Entry;
using CONTROL::Seat;
using CONTROL::Take;
using JOURNAL::Stroke;

void seated(Take &take, const String &said) {
  std::istringstream head(said);
  String line;
  if (std::getline(head, line)) take.lead = std::stoull("0" + line);
  while (std::getline(head, line)) {
    Seat seat;
    std::istringstream row(line);
    row >> seat.track >> seat.lane >> seat.kind >> seat.source >> seat.root;
    take.seats.push_back(seat);
  }
}

auto entered(Take &take, const Vector<String> &entries) -> Whole {
  Whole reached = 0;
  for (const String &said : entries) {
    const Entry entry = CONTROL::TAKE::read(said);
    if (entry.kind == Entry::REACHED) reached = entry.number;
    CONTROL::put(take, entry);
  }
  return reached;
}

void struck(Take &take, const Stroke &stroke, Whole at) {
  const Flag falls =
    stroke.kind == MIDI::Message::NOTE_ON && stroke.second != 0;
  const Entry entry = {
    .kind = falls ? Entry::STRUCK : Entry::LIFTED,
    .number = stroke.first,
    .at = at,
    .value = Float(stroke.second) / Float(CONTROL::LOUDEST)};
  if (!falls) return CONTROL::put(take, entry);
  for (Whole row = 0; row < take.seats.size(); ++row) {
    Entry seated = entry;
    seated.seat = row;
    if (take.seats[row].kind == KIND::NOTES) CONTROL::put(take, seated);
  }
}

void resumed(Take &take, const Vector<Stroke> &strokes, Whole reached) {
  if (reached == 0) return;
  const Whole stood = take.frames;
  for (const Stroke &stroke : strokes) {
    const Flag note = stroke.kind == MIDI::Message::NOTE_ON ||
                      stroke.kind == MIDI::Message::NOTE_OFF;
    if (!note || stroke.arrived <= reached) continue;
    const Whole since =
      (stroke.arrived - reached) * RATE / CONTROL::SECOND;
    const Whole at = CONTROL::moved(stood + since, take.lag);
    ::struck(take, stroke, at);
    take.frames = std::max(take.frames, at);
  }
}

void sounded(Take &take) {
  if (!take.sound.heard.empty())
    take.frames = std::max(
      take.frames, CONTROL::moved(take.sound.heard[0].size(), take.shift));
  if (take.passes.size() > 1) return;
  for (const JOURNAL::Run &run : take.sound.mixed)
    if (!run.lanes.empty() && run.at >= take.at)
      take.frames =
        std::max(take.frames, run.at - take.at + run.lanes[0].size());
}

}  // namespace

auto SOUND::CONTROL::TAKE::rebuilt(JOURNAL::Document &document) -> Take {
  Take take = {.at = document.at, .passes = {{0, document.at}}};
  ::seated(take, document.head);
  const Whole reached = ::entered(take, document.entries);
  ::resumed(take, document.strokes, reached);
  take.sound = std::exchange(document.sound, {});
  ::sounded(take);
  sealed(take);
  return take;
}
