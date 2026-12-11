// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot WHITE = "keywhite", BLACK = "keyblack";
constexpr STRING::Hot OUT = "out";
constexpr STRING::Hot TONIC = "keytonic";
constexpr STRING::Hot OFF = "off";
constexpr Whole FIRST = 1;
constexpr Whole SHARPS[] = {1, 3, 6, 8, 10};
constexpr Float ORIGIN = 0.0f;

auto standing(const Key &key) -> Flag {
  return SCORE::degree(key, key.tonic) != NONE;
}

auto dark(Whole pitch) -> Flag {
  for (Whole note : ::SHARPS)
    if (pitch % VIEWS::ROLL::SEMITONES == note) return true;
  return false;
}

auto spoken(const Key &key) -> String {
  if (!::standing(key)) return String(::OFF);
  return std::format("{} {}", SCORE::classed(key.tonic), key.scale);
}

}  // namespace

auto SOUND::VIEWS::ROLL::marked() -> Whole {
  return SCORE::pulsed(TRANSPORT::marker().position, TRANSPORT::held().tempos);
}

auto SOUND::VIEWS::ROLL::sectioned(STRING::Hot stem, Whole section, Whole pitch)
  -> String {
  if (section == 0) return std::format("{}.{}.{}", board(), stem, pitch);
  return std::format("{}.{}.{}.{}", board(), stem, section, pitch);
}

auto SOUND::VIEWS::ROLL::keyed(Float reach) -> Vector<Keyed> {
  const Vector<Key> &keys = TRANSPORT::held().keys;
  Vector<Keyed> sections;
  for (Whole row = 0; row < keys.size(); ++row)
    sections.push_back(
      {keys[row], SYSTEMS::placed(keys[row].at).x,
       row + 1 < keys.size() ? SYSTEMS::placed(keys[row + 1].at).x : reach});
  if (sections.empty()) sections.push_back({Key{}, ::ORIGIN, reach});
  return sections;
}

auto SOUND::VIEWS::ROLL::dressed(Whole pitch, const Key &key) -> String {
  const Whole degree = SCORE::degree(key, pitch);
  if (degree == ::FIRST) return String(::TONIC);
  const String face = String(::dark(pitch) ? ::BLACK : ::WHITE);
  if (degree != NONE) return face;
  return ::standing(key) ? face + ::OUT : face;
}

auto SOUND::VIEWS::ROLL::rekeyed(Vector<Key> &held) -> Flag {
  const Vector<Key> &keys = TRANSPORT::held().keys;
  Flag same = keys.size() == held.size();
  for (Whole row = 0; same && row < keys.size(); ++row)
    same = keys[row].at == held[row].at && keys[row].tonic == held[row].tonic &&
           keys[row].scale == held[row].scale;
  if (same) return false;
  held = keys;
  return true;
}

auto SOUND::VIEWS::ROLL::named(Whole pitch) -> String {
  if (pitch % SEMITONES != 0) return String();
  return std::format("C{}", Integer(pitch / SEMITONES) - ROWS::OCTAVE);
}

void SOUND::VIEWS::ROLL::keys(SHELL::Session &session) {
  session.print(
    std::format(
      "keys {} named {} step {:g} key {}", HIGHEST + 1, HIGHEST / SEMITONES + 1,
      STEP, ::spoken(TRANSPORT::keyed(marked()))));
  const Vector<Keyed> sections = keyed(GET::reach());
  for (Whole section = 1; section < sections.size(); ++section)
    session.print(
      std::format(
        "section {} at {} key {} from {:g} to {:g}", section,
        sections[section].key.at, ::spoken(sections[section].key),
        sections[section].from, sections[section].to));
}
