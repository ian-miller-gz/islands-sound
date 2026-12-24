// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>

#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole DEEP = 3, FINEST = 6;
constexpr Integer MOST = 7;

auto written(const Cursor &body) -> String {
  return spelled(String(
    body.bytes.begin() + static_cast<std::ptrdiff_t>(body.at),
    body.bytes.begin() + static_cast<std::ptrdiff_t>(body.end)));
}

void named(String &name, const Cursor &body) {
  if (name.empty()) name = ::written(body);
}

void tempo(Cursor &body, Whole at, File &file) {
  const Whole span = number(body, ::DEEP);
  if (body.torn || span == 0 || file.timed) return;
  file.tempos.push_back(
    {.at = at, .tempo = static_cast<Float>(MINUTE / Exact(span))});
}

void metre(Cursor &body, Whole at, File &file) {
  const Whole beats = byte(body), power = byte(body);
  if (body.torn || beats == 0 || power > ::FINEST) return;
  file.metres.push_back(
    {.at = at, .numerator = beats, .denominator = Whole{1} << power});
}

void keyed(Cursor &body, Whole at, File &file) {
  const Integer sharps = static_cast<int8_t>(byte(body));
  const Whole minor = byte(body);
  if (body.torn || sharps < -::MOST || sharps > ::MOST || minor > 1) return;
  Key key = MIDIFILE::keyed({.sharps = sharps, .minor = minor == 1});
  key.at = at;
  file.keys.push_back(key);
}

void tagged(const Cursor &body, Whole at, File &file) {
  const String text = ::written(body);
  if (!text.empty()) file.tags.push_back({.at = at, .text = text});
}

}  // namespace

void SOUND::MIDIFILE::noted(
  Cursor &body, Whole kind, Whole tick, Raw &raw, File &file) {
  Lane &lane = raw.lanes.back();
  const Whole at = raw.clock(tick);
  if (kind == NAME) ::named(lane.name, body);
  if (kind == INSTRUMENT) ::named(lane.instrument, body);
  if (kind == LYRIC) ++file.lyrics;
  if (kind == MARKER || kind == CUE) ::tagged(body, at, file);
  if (kind == PORT && body.at < body.end) lane.port = byte(body) & LOW;
  if (kind == PACE) ::tempo(body, at, file);
  if (kind == SIGNATURE) ::metre(body, at, file);
  if (kind == KEYED) ::keyed(body, at, file);
}
