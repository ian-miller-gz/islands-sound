// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <cmath>

#include "midifile.written.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole CLOCKS = 24, NOTATED = 8;
constexpr Whole DEEPEST = 0xFFFFFF;

auto packed(const Vector<Whole> &values) -> Vector<Byte> {
  Vector<Byte> bytes;
  for (const Whole value : values)
    bytes.push_back(static_cast<Byte>(value & BYTE));
  return bytes;
}

auto paced(const Tempo &row) -> Vector<Byte> {
  const Whole span = std::clamp(
    static_cast<Whole>(std::llround(MINUTE / Exact(row.tempo))), Whole{1},
    ::DEEPEST);
  return meta(PACE, ::packed({span >> (WIDTH * 2), span >> WIDTH, span}));
}

auto metred(const Metre &row) -> Vector<Byte> {
  const Whole power = static_cast<Whole>(std::countr_zero(row.denominator));
  return meta(
    MIDIFILE::SIGNATURE, ::packed({row.numerator, power, ::CLOCKS, ::NOTATED}));
}

auto spelt(const Key &row) -> Vector<Byte> {
  const Signature signature = MIDIFILE::signature(row);
  return meta(
    KEYED,
    ::packed(
      {static_cast<Whole>(signature.sharps), signature.minor ? 1U : 0U}));
}

}  // namespace

auto SOUND::MIDIFILE::before(const Written &one, const Written &other) -> Flag {
  return one.at != other.at ? one.at < other.at : one.rank < other.rank;
}

auto SOUND::MIDIFILE::meta(Whole kind, const Vector<Byte> &body)
  -> Vector<Byte> {
  Vector<Byte> bytes = ::packed({META, kind});
  varied(bytes, body.size());
  bytes.insert(bytes.end(), body.begin(), body.end());
  return bytes;
}

auto SOUND::MIDIFILE::text(Whole kind, const String &body) -> Vector<Byte> {
  return meta(kind, Vector<Byte>(body.begin(), body.end()));
}

auto SOUND::MIDIFILE::mapped(const File &file) -> Vector<Written> {
  Vector<Written> rows;
  if (!file.name.empty()) rows.push_back({.bytes = text(NAME, file.name)});
  for (const Tempo &row : file.tempos)
    rows.push_back({.at = row.at, .bytes = ::paced(row)});
  for (const Metre &row : file.metres)
    if (std::has_single_bit(row.denominator))
      rows.push_back({.at = row.at, .bytes = ::metred(row)});
  for (const Key &row : file.keys)
    if (!row.scale.empty())
      rows.push_back({.at = row.at, .bytes = ::spelt(row)});
  for (const Tag &row : file.tags)
    rows.push_back({.at = row.at, .bytes = text(MARKER, row.text)});
  return rows;
}
