// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.steps.hpp"

#include "sheet.gamut.hpp"

#include <utility>

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SIGN = SOUND::VIEWS::ROLL::STAFF::SIGN;

constexpr Whole BENDS[] = {
  SIGN::DOUBLE_FLAT, SIGN::FLAT, SIGN::NATURAL, SIGN::SHARP,
  SIGN::DOUBLE_SHARP};
constexpr Integer MIDDLE = 2, MOST = 4;

struct Bend {
  Integer seat = 0, bent = 0;
};

auto standing(
  const Vector<Bend> &bends, const SHEET::Gamut &gamut, const SHEET::Head &head)
  -> Integer {
  for (Whole at = bends.size(); at-- > 0;)
    if (bends[at].seat == head.seat) return bends[at].bent;
  return SHEET::worn(gamut, gamut.place[head.pitch]);
}

void bent(SHEET::Head &head, const SHEET::Gamut &held, Vector<Bend> &bends) {
  const Integer bent = held.bent[head.pitch];
  if (head.held || ::standing(bends, held, head) == bent) return;
  head.sign = ::BENDS[std::clamp<Integer>(bent + ::MIDDLE, 0, ::MOST)];
  bends.push_back({head.seat, bent});
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::altered(Measure &measure, const Bar &bar) {
  const Key *key = &bar.key;
  Whole next = 0;
  Vector<Bend> bends;
  for (Chord &chord : measure.chords) {
    for (; next < bar.turns.size(); ++next) {
      const Turn &turn = bar.turns[next];
      if (turn.at > chord.piece.at) break;
      if (lettered(*std::exchange(key, &turn.key), turn.key) != 0.0f)
        bends.clear();
    }
    for (Head &head : chord.heads) ::bent(head, gamut(*key), bends);
  }
}
