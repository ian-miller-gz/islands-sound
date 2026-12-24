// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.weights.hpp"
#include "sheet.ratios.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;
using SHEET::Chord;
using SHEET::Head;

constexpr Integer CLEAR = 6;

struct Spot {
  Vector<Head *> signs;
  Float west = 0.0f;
};

struct Slot {
  Integer low = 0;
  Float half = 0.0f;
};

auto reached(const Chord &chord, const Head &head, const SHEET::Stave &stave)
  -> Float {
  const Integer top = stave.top, foot = top + SHEET::SPAN;
  const Flag open = chord.piece.base >= SHEET::STEMLESS;
  const Flag lined = head.seat < top - 1 || head.seat > foot + 1;
  const Float half =
    lined ? RATIO::HEAD + WEIGHTS::REACH : (open ? RATIO::OPEN : RATIO::HEAD);
  const Float flip = head.flipped ? RATIO::FLIP : 0.0f;
  return half + (chord.down ? flip : -flip) - chord.aside;
}

auto slotted(Vector<Head *> &signs, Vector<Whole> &seats) -> Vector<Slot> {
  std::ranges::sort(signs, {}, &Head::seat);
  Vector<Slot> slots;
  for (const Head *head : signs) {
    Whole at = 0;
    while (at < slots.size() && head->seat - slots[at].low < ::CLEAR) ++at;
    if (at == slots.size()) slots.push_back({});
    const Float half = RATIO::SIGNS[head->sign];
    slots[at] = {head->seat, std::max(slots[at].half, half)};
    seats.push_back(at);
  }
  return slots;
}

void stood(::Spot &spot) {
  Vector<Whole> seats;
  const Vector<Slot> slots = ::slotted(spot.signs, seats);
  Vector<Float> edges = {spot.west + RATIO::APART};
  for (const Slot &slot : slots)
    edges.push_back(edges.back() + slot.half + slot.half + RATIO::BETWEEN);
  for (Whole at = 0; at < spot.signs.size(); ++at) {
    Head &head = *spot.signs[at];
    head.bend = edges[seats[at]] + RATIO::SIGNS[head.sign];
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::bent(
  Measure &measure, const Vector<Stave> &staves) {
  std::map<std::pair<Whole, Whole>, ::Spot> spots;
  for (Chord &chord : measure.chords) {
    if (chord.rest) continue;
    ::Spot &spot = spots[{chord.piece.at, chord.staff}];
    for (Head &head : chord.heads) {
      const Float west = ::reached(chord, head, staves[chord.staff]);
      spot.west = std::max(spot.west, west);
      if (head.sign != NONE) spot.signs.push_back(&head);
    }
  }
  for (auto &[at, spot] : spots) ::stood(spot);
}
