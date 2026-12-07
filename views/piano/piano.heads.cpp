// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "piano.heads.hpp"

namespace SOUND::VIEWS::ROLL {

namespace {

constexpr Drum DRUMS[] = {
  {52, 52, -3, CROSS, "", "piano.drums.china"},
  {55, 55, -3, CROSS, "", "piano.drums.splash"},
  {49, 49, -2, CROSS, "", "piano.drums.crash"},
  {57, 57, -2, CROSS, "", "piano.drums.crash"},
  {42, 42, -1, CROSS, "+", "piano.drums.hat"},
  {46, 46, -1, CROSS, "o", "piano.drums.open"},
  {51, 51, 0, CROSS, "", "piano.drums.ride"},
  {59, 59, 0, CROSS, "", "piano.drums.ride"},
  {53, 53, 0, DIAMOND, "", "piano.drums.bell"},
  {48, 48, 1, PLAIN, "", "piano.drums.high"},
  {50, 50, 1, PLAIN, "", "piano.drums.high"},
  {45, 45, 2, PLAIN, "", "piano.drums.tom"},
  {47, 47, 2, PLAIN, "", "piano.drums.tom"},
  {38, 38, 3, PLAIN, "", "piano.drums.snare"},
  {40, 40, 3, PLAIN, "", "piano.drums.snare"},
  {37, 37, 3, PLAIN, "", "piano.drums.stick"},
  {41, 41, 5, PLAIN, "", "piano.drums.floor"},
  {43, 43, 5, PLAIN, "", "piano.drums.floor"},
  {35, 36, 7, PLAIN, "", "piano.drums.kick", true},
  {44, 44, 9, CROSS, "", "piano.drums.pedal", true},
};

constexpr Drum NONE = {};

}  // namespace

auto GET::drum(Whole note) -> const Drum * {
  for (const Drum &drum : DRUMS)
    if (note >= drum.from && note <= drum.to) return &drum;
  return nullptr;
}

auto GET::drums() -> Vector<AUDIO::PLUGIN::Voice> {
  Vector<AUDIO::PLUGIN::Voice> voices;
  for (const Drum &drum : DRUMS)
    if (std::ranges::none_of(voices, [&](const AUDIO::PLUGIN::Voice &voice) {
          return voice.name == TEXT::get(drum.name);
        }))
      voices.push_back({TEXT::get(drum.name), drum.to});
  return voices;
}

auto headed(Whole note) -> STRING::Hot {
  const Drum *drum = GET::drum(note);
  return (drum ? *drum : NONE).head;
}

auto marked(Whole note) -> STRING::Hot {
  const Drum *drum = GET::drum(note);
  return (drum ? *drum : NONE).mark;
}

}  // namespace SOUND::VIEWS::ROLL
