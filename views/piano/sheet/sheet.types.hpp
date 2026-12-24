// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>
#include <common.hpp>
#include <map>
#include <ranges>
#include <span>
#include <tuple>

#include "../../../transport.hpp"
#include "../piano.pips.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

struct Sound {
  Whole at = 0, length = 0, pitch = 0, row = NONE, loud = 0;
  auto operator==(const Sound &) const -> Bool = default;
};

struct Source {
  Vector<Sound> sounds;
  Vector<TRANSPORT::Section> metres;
  Vector<Key> keys;
  Vector<SOUND::Span> loops;
  Vector<Tempo> tempos;
  Vector<Tag> tags;
  Flag drums = false, looping = false, bare = false;
  Whole close = 0, reach = 0, gathered = 0, lining = 0;
  Float wide = 0.0f, zone = 0.0f, edge = 0.0f, density = 0.0f, least = 1.0f;
};

struct Turn {
  Whole at = 0;
  Key key;
};

constexpr Whole SPARES = 4;

struct Bar {
  Whole at = 0, length = 0, number = 0;
  Whole numerator = METRE, denominator = METRE, beat = PULSES;
  Key key;
  Whole split = 0;
  Vector<Turn> turns;
  Flag metred = false, keyed = false, spare = false;
  Flag opens = false, closes = false;
};

struct Tone {
  Sound sound;
  Whole from = 0, to = 0, staff = 0;
  Integer seat = 0;
};

struct Triplet {
  Whole staff = 0, at = 0, close = 0;
};

struct Take {
  Vector<Tone> tones;
  Vector<Triplet> triplets;
};

}  // namespace SOUND::VIEWS::ROLL::SHEET
