// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.gamut.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Whole LOWEST = 55, HIGHEST = 67, NEAR = 120;
constexpr Integer PARTED = 4, MOVED = 1, UNDER = 9, OVER = 11;

using Sounds = Vector<const SHEET::Sound *>;

auto lined(const SHEET::Sound &one, const SHEET::Sound &two) -> Flag {
  const Whole ends = one.at + one.length;
  const Whole apart = ends > two.at ? ends - two.at : two.at - ends;
  const Whole leap =
    one.pitch > two.pitch ? one.pitch - two.pitch : two.pitch - one.pitch;
  return apart <= ::NEAR && leap <= CLASSES && two.at > one.at;
}

auto costly(const Sounds &sounds, const SHEET::Gamut &gamut, Whole split)
  -> Integer {
  Integer cost = 0;
  for (const SHEET::Sound *one : sounds) {
    const Integer place = gamut.place[one->pitch];
    cost += std::max<Integer>(
      one->pitch >= split ? place - ::UNDER : ::OVER - place, 0);
    for (const SHEET::Sound *two : sounds)
      if (::lined(*one, *two) && (one->pitch < split) != (two->pitch < split))
        cost += ::PARTED;
  }
  return cost;
}

auto parted(const Sounds &sounds, const SHEET::Bar &bar, Whole standing)
  -> Whole {
  const SHEET::Gamut &gamut = SHEET::gamut(bar.key);
  Whole best = standing;
  Integer least = ::costly(sounds, gamut, standing) - ::MOVED;
  for (Whole split = ::LOWEST; split <= ::HIGHEST; ++split) {
    const Integer cost = ::costly(sounds, gamut, split);
    if (cost < least) least = cost, best = split;
  }
  return best;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::handed(
  Vector<Bar> &bars, const Source &source, const Vector<Stave> &staves) {
  if (staves.size() == 1) return;
  Vector<Sounds> held(bars.size());
  for (const Sound &one : source.sounds) {
    const auto next = std::ranges::upper_bound(bars, one.at, {}, &Bar::at);
    if (next != bars.begin()) held[next - bars.begin() - 1].push_back(&one);
  }
  Whole standing = SPLIT;
  for (Whole bar = 0; bar < bars.size(); ++bar) {
    standing = ::parted(held[bar], bars[bar], standing);
    bars[bar].split = standing;
  }
}
