// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.quantised.hpp"
#include "sheet.steps.hpp"

#include "../../../score.hpp"
#include "../piano.places.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

auto before(const SHEET::Tone &one, const SHEET::Tone &two) -> Flag {
  return std::tie(one.staff, one.sound.at, one.sound.pitch) <
         std::tie(two.staff, two.sound.at, two.sound.pitch);
}

void keyed(
  SHEET::Tone &tone, const Vector<SHEET::Bar> &bars,
  const Vector<SHEET::Stave> &staves) {
  const SHEET::Bar &bar = bars[SHEET::held(bars, tone.from)];
  const Key &key = SHEET::standing(bar, tone.from - bar.at);
  const Whole split = tone.staff == 0 ? 0 : tone.sound.pitch + 1;
  tone.seat = SHEET::stood(staves, key, tone.sound.pitch, split).seat;
}

auto stood(
  const SHEET::Source &source, const Vector<SHEET::Bar> &bars,
  const Vector<SHEET::Stave> &staves) -> Vector<SHEET::Tone> {
  Vector<SHEET::Tone> tones;
  for (const SHEET::Sound &sound : source.sounds) {
    const Key key = SCORE::keyed(source.keys, sound.at);
    const Whole split = bars[SHEET::held(bars, sound.at)].split;
    const SHEET::Stand stand = SHEET::stood(staves, key, sound.pitch, split);
    if (stand.seat == STAFF::NOWHERE) continue;
    tones.push_back({sound, sound.at, sound.at, stand.staff, stand.seat});
  }
  std::ranges::sort(tones, ::before);
  return tones;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::quantised(
  const Source &source, const Vector<Bar> &bars, const Vector<Stave> &staves)
  -> Take {
  Take take = {::stood(source, bars, staves), {}};
  for (Whole staff = 0; staff < staves.size(); ++staff) {
    const std::ranges::subrange held =
      std::ranges::equal_range(take.tones, staff, {}, &Tone::staff);
    const std::span<Tone> tones(held.begin(), held.end());
    Whole next = 0;
    for (const Bar &bar : bars)
      next += placed(tones.subspan(next), bar, staff, take.triplets);
    std::ranges::stable_sort(tones, {}, &Tone::from);
    ended(tones, bars, take.triplets);
    for (Tone &tone : tones) ::keyed(tone, bars, staves);
  }
  return take;
}
