// SPDX-License-Identifier: AGPL-3.0-or-later
#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole KINDS = 0xF0, CHANNEL = 0x0F;

struct Walk {
  Whole tick = 0, status = 0;
  Flag over = false;
};

auto paired(Whole kind) -> Flag { return kind != PROGRAM && kind != PRESSURE; }

void voiced(Cursor &cursor, const Walk &walk, Raw &raw, File &file) {
  const Whole kind = walk.status & ::KINDS;
  const Whole first = byte(cursor);
  const Whole second = ::paired(kind) ? byte(cursor) : 0;
  if (((first | second) & HIGH) != 0) cursor.torn = true;
  if (cursor.torn) return;
  if (kind == TOUCH || kind == PRESSURE) return void(++file.touches);
  raw.edges.push_back(
    {.at = walk.tick,
     .track = raw.lanes.size() - 1,
     .channel = raw.lanes.back().port * PORTED + (walk.status & ::CHANNEL),
     .status = kind,
     .first = first,
     .second = second});
}

void apart(Cursor &cursor, Whole status, Walk &walk, Raw &raw, File &file) {
  const Flag meta = status == META;
  if (!meta && status != SYSTEM && status != ESCAPE) {
    cursor.torn = true;
    return;
  }
  const Whole kind = meta ? byte(cursor) : 0;
  const Whole size = varied(cursor);
  if (cursor.torn || size > cursor.end - cursor.at) {
    cursor.torn = true;
    return;
  }
  Cursor body{.bytes = cursor.bytes, .at = cursor.at, .end = cursor.at + size};
  cursor.at += size;
  walk.over = meta && kind == END;
  if (meta) noted(body, kind, walk.tick, raw, file);
}

void stepped(Cursor &cursor, Walk &walk, Raw &raw, File &file) {
  if (cursor.at >= cursor.end) return void(cursor.torn = true);
  const Whole ahead = static_cast<unsigned char>(cursor.bytes[cursor.at]);
  if (ahead >= SYSTEM) return ::apart(cursor, byte(cursor), walk, raw, file);
  if ((ahead & HIGH) != 0) walk.status = byte(cursor);
  if (walk.status == 0) return void(cursor.torn = true);
  ::voiced(cursor, walk, raw, file);
}

}  // namespace

auto SOUND::MIDIFILE::walked(Cursor &cursor, Raw &raw, File &file)
  -> STRING::Hot {
  raw.lanes.emplace_back();
  Walk walk;
  while (cursor.at < cursor.end && !walk.over) {
    walk.tick += varied(cursor);
    if (raw.clock(walk.tick) > LONGEST) return REFUSAL::LONG;
    ::stepped(cursor, walk, raw, file);
    if (cursor.torn) return REFUSAL::DAMAGED;
  }
  raw.lanes.back().ends = walk.tick;
  return "";
}
