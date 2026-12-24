// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../transport.hpp"
#include "commands.song.internal.hpp"

void SOUND::COMMANDS::SONG::retimed(
  MIDIFILE::File &file, const Laying &laying) {
  const auto at = [&](Whole pulse) {
    const Whole frame = laying.zero + SCORE::framed(pulse, file.tempos);
    return TRANSPORT::pulsed(frame) - laying.base;
  };
  file.length = at(file.length);
  for (Tag &tag : file.tags) tag.at = at(tag.at);
  for (MIDIFILE::Part &part : file.parts) {
    for (Note &note : part.notes) {
      const Whole ends = at(note.at + note.length);
      note.at = at(note.at);
      note.length = std::max(ends, note.at + 1) - note.at;
    }
    for (Turn &turn : part.turns) turn.at = at(turn.at);
    for (Turn &turn : part.bends) turn.at = at(turn.at);
    for (Choice &choice : part.choices) choice.at = at(choice.at);
  }
}
