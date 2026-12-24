// SPDX-License-Identifier: AGPL-3.0-or-later
#include "midifile.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole FIFTH = 7, RELATIVE = 9;
constexpr Integer MOST = 6;
constexpr STRING::Hot MAJOR = "major", MINOR = "minor";

struct Mode {
  STRING::Hot scale;
  Whole above = 0;
  Flag minor = false;
};

constexpr Mode MODES[] = {
  {::MAJOR, 0, false},      {::MINOR, ::RELATIVE, true}, {"harmonic", 9, true},
  {"melodic", 9, true},     {"dorian", 2, false},        {"phrygian", 4, false},
  {"lydian", 5, false},     {"mixolydian", 7, false},    {"locrian", 11, false},
  {"pentatonic", 0, false}, {"blues", ::RELATIVE, true}};

}  // namespace

auto SOUND::MIDIFILE::keyed(const Signature &signature) -> Key {
  const Whole turns =
    static_cast<Whole>(signature.sharps + static_cast<Integer>(CLASSES));
  const Whole home = signature.minor ? ::RELATIVE : 0;
  return {
    .tonic = (turns * ::FIFTH + home) % CLASSES,
    .scale = signature.minor ? ::MINOR : ::MAJOR};
}

auto SOUND::MIDIFILE::signature(const Key &key) -> Signature {
  for (const Mode &mode : ::MODES) {
    if (key.scale != mode.scale) continue;
    const Whole major = (key.tonic + CLASSES - mode.above) % CLASSES;
    const Integer sharps = static_cast<Integer>(major * ::FIFTH % CLASSES);
    const Integer around = static_cast<Integer>(CLASSES);
    return {
      .sharps = sharps > ::MOST ? sharps - around : sharps,
      .minor = mode.minor};
  }
  return {};
}
