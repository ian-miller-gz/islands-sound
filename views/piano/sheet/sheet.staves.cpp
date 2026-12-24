// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

#include "sheet.gamut.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

constexpr Whole LOWEST = 55, HIGHEST = 64, LAST = 127;

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::staved(const Source &source) -> Vector<Stave> {
  if (source.drums) return {{0, CLEF::DRUMS}};
  const auto over = [](const Sound &one) { return one.pitch >= ::LOWEST; };
  const auto under = [](const Sound &one) { return one.pitch <= ::HIGHEST; };
  if (!source.sounds.empty() && std::ranges::all_of(source.sounds, over))
    return {{0, CLEF::TREBLE}};
  if (!source.sounds.empty() && std::ranges::all_of(source.sounds, under))
    return {{BASS, CLEF::BASS}};
  return {{0, CLEF::TREBLE}, {BASS + APART, CLEF::BASS}};
}

auto SOUND::VIEWS::ROLL::SHEET::stood(
  const Vector<Stave> &staves, const Key &key, Whole pitch, Whole split)
  -> Stand {
  if (staves.front().clef == CLEF::DRUMS) return {0, STAFF::placed(pitch)};
  const Integer place = gamut(key).place[std::min(pitch, ::LAST)];
  if (staves.size() == 1 || pitch >= split) return {0, place};
  return {1, place + APART};
}

auto SOUND::VIEWS::ROLL::SHEET::sounded(
  const Vector<Stave> &staves, const Key &key, Integer seat) -> Whole {
  if (staves.size() == 1) return natural(key, seat);
  const Integer gap = MIDDLE + APART / 2;
  if (seat < gap) return natural(key, std::min(seat, MIDDLE));
  return natural(key, std::max(seat - APART, MIDDLE));
}
