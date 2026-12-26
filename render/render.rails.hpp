// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "render.internal.hpp"

namespace SOUND::RENDER::STRUCK {

struct Rail {
  struct Notes {
    static constexpr Whole ROWS = AUDIO::PLUGIN::Event::CHANNELS + 1;
    Whole open = 0;
    Byte strikes[ROWS][GRAPH::PITCHES] = {};
  };
  Whole number = NONE;
  Flag held[GRAPH::PITCHES] = {};
  Notes sounds;
};

void counted(Rail::Notes &notes, Whole channel, Whole pitch, Flag struck);

template <typename Use>
void ended(const Rail::Notes &notes, Use use) {
  if (notes.open == 0) return;
  for (Whole row = 0; row < Rail::Notes::ROWS; ++row)
    for (Whole pitch = 0; pitch < GRAPH::PITCHES; ++pitch)
      for (Byte strike = 0; strike < notes.strikes[row][pitch]; ++strike)
        use(
          AUDIO::PLUGIN::Event{
            .kind = AUDIO::PLUGIN::Event::NOTE_OFF,
            .index = pitch,
            .channel = row + 1 < Rail::Notes::ROWS ? row : NONE});
}

auto found(Whole number) -> Rail *;

auto rail(const String &root, Whole out) -> Rail &;

void cleared();

}  // namespace SOUND::RENDER::STRUCK
