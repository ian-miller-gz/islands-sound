// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.internal.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

auto placed(Whole at) -> String { return std::format("{}", at); }

auto told(const Tempo &row) -> String { return std::format("{}", row.tempo); }

auto told(const Metre &row) -> String {
  return std::format("{}/{}", row.numerator, row.denominator);
}

auto told(const Key &row) -> String {
  return std::format("{} {}", row.tonic, row.scale);
}

template <typename Row>
void restated(
  Edit &edit, STRING::Hot fact, const Vector<Row> &stands,
  const Vector<Row> &rows, Whole base) {
  if (rows.empty()) return;
  Vector<Whole> spare;
  for (const Row &row : stands)
    if (row.at > base) spare.push_back(row.at);
  for (const Whole at : spare) SONG::stated(edit, fact, ::placed(at), {});
  for (const Row &row : rows)
    SONG::stated(edit, fact, ::placed(base + row.at), ::told(row));
}

auto standing(Whole at) -> Flag {
  for (const Tag &tag : TRANSPORT::held().tags)
    if (tag.at == at) return true;
  return false;
}

}  // namespace

auto SOUND::COMMANDS::SONG::bare() -> Flag {
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
      if (!lane.clips.empty() || !lane.outtakes.empty()) return false;
  return true;
}

void SOUND::COMMANDS::SONG::stated(
  Edit &edit, STRING::Hot fact, const String &at, const String &now) {
  Change change = {.word = fact, .at = at, .now = now};
  change.stood = COMMANDS::stated(change);
  if (change.stood == now || !COMMANDS::state(change, now)) return;
  edit.changes.push_back(change);
}

void SOUND::COMMANDS::SONG::mapped(const MIDIFILE::File &file, Laying &laying) {
  const Setting stood = TRANSPORT::held();
  Edit &edit = laying.edit;
  ::restated(
    edit, HISTORY::WORD::TEMPO, stood.tempos, file.tempos, laying.base);
  ::restated(
    edit, HISTORY::WORD::METRE, stood.metres, file.metres, laying.base);
  ::restated(edit, HISTORY::WORD::SCALE, stood.keys, file.keys, laying.base);
}

void SOUND::COMMANDS::SONG::marked(const MIDIFILE::File &file, Laying &laying) {
  for (Whole row = 0; row < file.tags.size();) {
    const Whole at = file.tags[row].at;
    String text = file.tags[row].text;
    while (++row < file.tags.size() && file.tags[row].at == at)
      text += ", " + file.tags[row].text;
    if (::standing(laying.base + at)) continue;
    const String where = ::placed(laying.base + at);
    stated(laying.edit, HISTORY::WORD::TAG, where, where + " " + text);
  }
}
