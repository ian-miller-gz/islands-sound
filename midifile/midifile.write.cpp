// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "midifile.internal.hpp"
#include "midifile.written.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole FORMAT = 1, HEAD = 6;

void counted(Vector<Byte> &bytes, Whole value, Whole width) {
  for (Whole index = width; index > 0; --index)
    bytes.push_back(static_cast<Byte>((value >> ((index - 1) * WIDTH)) & BYTE));
}

void tagged(Vector<Byte> &bytes, STRING::Hot tag) {
  bytes.insert(bytes.end(), tag, tag + TAG);
}

auto reach(const File &file) -> Whole {
  Whole ends = file.length;
  for (const Part &part : file.parts)
    for (const Note &note : part.notes)
      ends = std::max(ends, note.at + note.length);
  return std::min(ends, LONGEST);
}

auto told(Vector<Written> rows, Whole ends) -> Vector<Byte> {
  std::ranges::stable_sort(rows, before);
  Vector<Byte> bytes;
  Whole at = 0;
  for (const Written &row : rows) {
    const Whole tick = std::clamp(row.at, at, ends);
    varied(bytes, tick - at);
    bytes.insert(bytes.end(), row.bytes.begin(), row.bytes.end());
    at = tick;
  }
  varied(bytes, ends - at);
  const Vector<Byte> end = meta(END, {});
  bytes.insert(bytes.end(), end.begin(), end.end());
  return bytes;
}

void laid(Vector<Byte> &bytes, const Vector<Written> &rows, Whole ends) {
  const Vector<Byte> body = ::told(rows, ends);
  ::tagged(bytes, TRACK);
  ::counted(bytes, body.size(), LONG);
  bytes.insert(bytes.end(), body.begin(), body.end());
}

}  // namespace

auto SOUND::MIDIFILE::write(const File &file) -> Vector<Byte> {
  Vector<Byte> bytes;
  ::tagged(bytes, HEADER);
  ::counted(bytes, ::HEAD, LONG);
  ::counted(bytes, ::FORMAT, SHORT);
  ::counted(bytes, file.parts.size() + 1, SHORT);
  ::counted(bytes, PULSES, SHORT);
  const Whole ends = ::reach(file);
  ::laid(bytes, mapped(file), ends);
  for (const Part &part : file.parts) ::laid(bytes, played(part), ends);
  return bytes;
}
