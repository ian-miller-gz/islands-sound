// SPDX-License-Identifier: AGPL-3.0-or-later
#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole BRIEFEST = 6;
constexpr Whole PATTERNS = 2;
constexpr Whole FILMED = 0x8000;
constexpr Whole SIGNED = 256;
constexpr Whole DROPPED = 29, NEAR = 30, NUMERATOR = 1000, DENOMINATOR = 1001;
constexpr Whole SECOND = 2;

auto clocked(Whole division) -> Clock {
  if ((division & ::FILMED) == 0) return {.pulses = PULSES, .over = division};
  const Whole frames = ::SIGNED - (division >> WIDTH);
  const Whole ticks = division & BYTE;
  if (frames == ::DROPPED)
    return {
      .pulses = PULSES * ::SECOND * ::DENOMINATOR,
      .over = ::NEAR * ::NUMERATOR * ticks};
  return {.pulses = PULSES * ::SECOND, .over = frames * ticks};
}

auto chunked(Cursor &cursor, Raw &raw, File &file) -> STRING::Hot {
  const Flag track = tagged(cursor, TRACK);
  const Whole size = number(cursor, LONG);
  if (cursor.torn || size > cursor.end - cursor.at) return REFUSAL::CUT;
  Cursor body{.bytes = cursor.bytes, .at = cursor.at, .end = cursor.at + size};
  cursor.at += size;
  return track ? walked(body, raw, file) : "";
}

}  // namespace

auto SOUND::MIDIFILE::Clock::operator()(Whole tick) const -> Whole {
  return (tick * pulses + over / 2) / over;
}

auto SOUND::MIDIFILE::headed(Cursor &cursor, Raw &raw, File &file)
  -> STRING::Hot {
  if (!tagged(cursor, HEADER)) return REFUSAL::FOREIGN;
  const Whole size = number(cursor, LONG);
  const Whole body = cursor.at;
  raw.format = number(cursor, SHORT);
  raw.count = number(cursor, SHORT);
  const Whole division = number(cursor, SHORT);
  if (cursor.torn || size > cursor.end - body) return REFUSAL::CUT;
  if (size < ::BRIEFEST) return REFUSAL::DAMAGED;
  if (raw.format == ::PATTERNS) return REFUSAL::SEPARATE;
  if (raw.format > ::PATTERNS) return REFUSAL::UNKNOWN;
  raw.clock = ::clocked(division);
  if (raw.clock.over == 0) return REFUSAL::CLOCKLESS;
  file.timed = (division & ::FILMED) != 0;
  cursor.at = body + size;
  return "";
}

auto SOUND::MIDIFILE::read(const Vector<Byte> &bytes, File &file)
  -> STRING::Hot {
  file = {};
  if (bytes.size() > HEAVIEST) return REFUSAL::LARGE;
  Raw raw;
  Cursor cursor{.bytes = bytes, .end = bytes.size()};
  STRING::Hot why = headed(cursor, raw, file);
  while (why[0] == '\0' && raw.lanes.size() < raw.count)
    why = ::chunked(cursor, raw, file);
  if (why[0] == '\0') why = parted(raw, file);
  if (why[0] == '\0') settled(file);
  return why;
}
