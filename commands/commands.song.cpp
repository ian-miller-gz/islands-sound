// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>

#include "../commands.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.song.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr STRING::Hot ACT = "import";
constexpr STRING::Hot UNREADABLE = "unreadable";
constexpr STRING::Hot LAID = "told.song.laid", KEPT = "told.song.kept";

auto refused(STRING::Hot why) -> Answer {
  return {std::format("{} refused: {}", ::ACT, why), why, false};
}

auto stemmed(const String &path) -> String {
  return std::filesystem::path(path).stem().string();
}

auto opened(const String &path, MIDIFILE::File &file) -> STRING::Hot {
  Vector<Byte> bytes;
  if (IO::read(path, bytes) != 0) return ::UNREADABLE;
  return MIDIFILE::read(bytes, file);
}

auto begun(const String &path, Whole at) -> SONG::Laying {
  SONG::Laying laying;
  laying.frame = at;
  laying.base = TRANSPORT::pulsed(laying.frame);
  laying.zero = TRANSPORT::framed(laying.base);
  laying.edit = {
    .act = ::ACT, .said = std::format("{} {}", ::ACT, ::stemmed(path))};
  return laying;
}

void measured(const MIDIFILE::File &file, SONG::Laying &laying) {
  Whole ends = std::max(file.length, Whole{1});
  for (const MIDIFILE::Part &part : file.parts)
    for (const Note &note : part.notes)
      ends = std::max(ends, note.at + note.length);
  const Whole last = TRANSPORT::barred(laying.base + ends - 1).to;
  laying.length = std::max(last, laying.base + ends) - laying.base;
}

void laid(const MIDIFILE::Part &part, SONG::Laying &laying) {
  const String name = SONG::called(part);
  SONG::Strip strip = SONG::stripped(name, laying);
  SONG::written(strip, part, name, laying);
  SONG::seated(strip, part, laying);
  SONG::recorded(strip, laying);
}

auto told(const String &path, const MIDIFILE::File &file, Whole at, Flag bare)
  -> Answer {
  Whole notes = 0;
  for (const MIDIFILE::Part &part : file.parts) notes += part.notes.size();
  return {
    std::format(
      "imported {} tracks {} notes {} at {}", ::stemmed(path),
      file.parts.size(), notes, at),
    TEXT::fill(bare ? ::LAID : ::KEPT, ::stemmed(path), file.parts.size())};
}

}  // namespace

auto SOUND::COMMANDS::SONG::Laying::framed(Whole at) const -> Whole {
  return TRANSPORT::framed(base + at) - zero;
}

auto SOUND::COMMANDS::SONG::refusal(const String &path) -> STRING::Hot {
  MIDIFILE::File file;
  return ::opened(path, file);
}

auto SOUND::COMMANDS::SONG::imported(const String &path, Whole at) -> Answer {
  MIDIFILE::File file;
  if (const STRING::Hot why = ::opened(path, file); why[0] != '\0')
    return ::refused(why);
  Laying laying = ::begun(path, at == NONE ? TRANSPORT::marker().position : at);
  const Flag empty = bare();
  if (empty)
    mapped(file, laying);
  else if (file.timed)
    retimed(file, laying);
  marked(file, laying);
  ::measured(file, laying);
  for (const MIDIFILE::Part &part : file.parts) ::laid(part, laying);
  HISTORY::record(laying.edit);
  return ::told(path, file, laying.frame, empty);
}

auto SOUND::COMMANDS::SONG::founded(const String &path) -> Answer {
  if (const STRING::Hot why = refusal(path); why[0] != '\0')
    return ::refused(why);
  COMMANDS::fresh();
  return imported(path, 0);
}
