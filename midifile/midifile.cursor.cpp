// SPDX-License-Identifier: AGPL-3.0-or-later
#include "midifile.internal.hpp"

namespace {

constexpr Whole GROUPS = 4;

}  // namespace

auto SOUND::MIDIFILE::byte(Cursor &cursor) -> Whole {
  if (cursor.at >= cursor.end) {
    cursor.torn = true;
    return 0;
  }
  return static_cast<Whole>(
    static_cast<unsigned char>(cursor.bytes[cursor.at++]));
}

auto SOUND::MIDIFILE::number(Cursor &cursor, Whole width) -> Whole {
  Whole value = 0;
  for (Whole index = 0; index < width; ++index)
    value = (value << WIDTH) | byte(cursor);
  return value;
}

auto SOUND::MIDIFILE::varied(Cursor &cursor) -> Whole {
  Whole value = 0;
  for (Whole index = 0; index < ::GROUPS; ++index) {
    const Whole group = byte(cursor);
    value = (value << SEVEN) | (group & LOW);
    if ((group & HIGH) == 0) return value;
  }
  cursor.torn = true;
  return 0;
}

auto SOUND::MIDIFILE::tagged(Cursor &cursor, STRING::Hot tag) -> Flag {
  Flag held = true;
  for (Whole index = 0; index < TAG; ++index)
    held &= byte(cursor) == static_cast<Whole>(tag[index]);
  return held && !cursor.torn;
}
