// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "midifile.written.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole GROUPS = 4, MASK = 0x0F;
constexpr Whole HIGHEST = 16383, TOP = 127;

struct Pen {
  Vector<Written> &rows;
  Whole channel = 0;

  void put(Whole at, Whole rank, Whole status, Vector<Whole> data) const {
    Vector<Byte> bytes{static_cast<Byte>(status | (channel & ::MASK))};
    for (const Whole value : data) bytes.push_back(static_cast<Byte>(value));
    rows.push_back({.at = at, .rank = rank, .bytes = std::move(bytes)});
  }

  void turn(Whole at, Whole number, Whole value) const {
    put(at, Written::GOVERNED, CONTROL, {number, value});
  }
};

auto seven(Float value) -> Whole {
  return static_cast<Whole>(std::lround(std::clamp(value, 0.0f, FULL)));
}

auto ranged(const Vector<Turn> &bends) -> Float {
  Float widest = RANGE;
  for (const Turn &bend : bends)
    widest = std::max(widest, std::ceil(std::abs(bend.value)));
  return std::min(widest, FULL);
}

void bent(const Pen &pen, const Vector<Turn> &bends) {
  if (bends.empty()) return;
  const Float range = ::ranged(bends);
  pen.turn(0, LISTING, 0);
  pen.turn(0, LISTED, 0);
  pen.turn(0, DATA, static_cast<Whole>(range));
  pen.turn(0, FINE, 0);
  pen.turn(0, LISTING, ::TOP);
  pen.turn(0, LISTED, ::TOP);
  for (const Turn &bend : bends) {
    const Float turned = bend.value / range * Float(CENTRE) + Float(CENTRE);
    const Whole value = static_cast<Whole>(
      std::lround(std::clamp(turned, 0.0f, Float(::HIGHEST))));
    pen.put(bend.at, Written::GOVERNED, BEND, {value & LOW, value >> SEVEN});
  }
}

void struck(const Pen &pen, const Note &note) {
  const Whole pitch = std::min(note.pitch, ::TOP);
  const Whole force = std::max(Whole{1}, ::seven(note.velocity * FULL));
  pen.put(note.at, Written::STRUCK, ON, {pitch, force});
  pen.put(
    note.at + std::max(note.length, Whole{1}), Written::RELEASED, OFF,
    {pitch, 0});
}

}  // namespace

void SOUND::MIDIFILE::varied(Vector<Byte> &bytes, Whole value) {
  Flag begun = false;
  for (Whole group = ::GROUPS; group > 0; --group) {
    const Whole part = (value >> ((group - 1) * SEVEN)) & LOW;
    begun |= part != 0 || group == 1;
    if (begun)
      bytes.push_back(static_cast<Byte>(group == 1 ? part : part | HIGH));
  }
}

auto SOUND::MIDIFILE::played(const Part &part) -> Vector<Written> {
  Vector<Written> rows;
  if (!part.name.empty()) rows.push_back({.bytes = text(NAME, part.name)});
  if (part.channel >= PORTED)
    rows.push_back(
      {.bytes = meta(PORT, {static_cast<Byte>(part.channel / PORTED)})});
  const Pen pen{.rows = rows, .channel = part.channel};
  for (const Turn &turn : part.turns)
    pen.turn(turn.at, turn.number & LOW, ::seven(turn.value));
  for (const Choice &choice : part.choices)
    pen.put(choice.at, Written::GOVERNED, PROGRAM, {choice.program & LOW});
  ::bent(pen, part.bends);
  for (const Note &note : part.notes) ::struck(pen, note);
  return rows;
}
