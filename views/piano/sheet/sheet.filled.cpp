// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.voices.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Part;
using SHEET::Triplet;

using Held = Vector<const SHEET::Tone *>;

struct Desk {
  Vector<Vector<Held>> tones;
  Vector<Vector<Vector<Triplet>>> triplets;
};

auto dealt(
  const SHEET::Take &take, const Vector<SHEET::Bar> &bars, Whole staves,
  Flag drums) -> Desk {
  Desk desk = {
    Vector<Vector<Held>>(staves, Vector<Held>(bars.size())),
    Vector<Vector<Vector<Triplet>>>(
      staves, Vector<Vector<Triplet>>(bars.size()))};
  for (const SHEET::Tone &tone : take.tones)
    for (Whole bar = SHEET::held(bars, tone.from); bar < bars.size(); ++bar) {
      if (bars[bar].at >= std::max(tone.to, tone.from + 1)) break;
      if (bars[bar].at + bars[bar].length <= tone.from) break;
      desk.tones[tone.staff][bar].push_back(&tone);
      if (drums) break;
    }
  for (const Triplet &one : take.triplets) {
    const Whole bar = SHEET::held(bars, one.at), at = bars[bar].at;
    desk.triplets[one.staff][bar].push_back(
      {one.staff, one.at - at, one.close - at});
  }
  return desk;
}

void silent(SHEET::Measure &measure, const SHEET::Bar &bar, Whole staff) {
  SHEET::Chord chord;
  chord.piece = {0, bar.length, 4 * PULSES, 0};
  chord.staff = staff;
  chord.rest = chord.full = true;
  measure.chords.push_back(chord);
}

void staffed(
  SHEET::Measure &measure, const SHEET::Bar &bar, const Vector<Part> &parts,
  const Vector<Triplet> &triplets, SHEET::Stream stream) {
  const auto low = [](const Part &one) { return one.voice != 0; };
  const auto high = [](const Part &one) { return one.voice == 0; };
  const Flag lower = std::ranges::any_of(parts, low);
  const Flag upper = std::ranges::any_of(parts, high);
  if (!upper) ::silent(measure, bar, stream.staff);
  stream.paired = lower;
  if (upper) SHEET::written(measure, bar, parts, triplets, stream);
  stream.voice = 1;
  if (lower) SHEET::written(measure, bar, parts, triplets, stream);
}

void shortened(const Vector<Part> &parts, const SHEET::Bar &bar, Held &cut) {
  for (const Part &part : parts)
    for (const SHEET::Tone *tone : part.tones)
      if (part.to < bar.length && tone->to > bar.at + bar.length)
        cut.push_back(tone);
}

void kept(Held &tones, const Held &cut) {
  std::erase_if(tones, [&](const SHEET::Tone *tone) {
    return std::ranges::find(cut, tone) != cut.end();
  });
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::filled(
  const Take &take, const Vector<Bar> &bars, Whole staves, Flag drums)
  -> Vector<Measure> {
  Desk desk = ::dealt(take, bars, staves, drums);
  Vector<Measure> measures(bars.size());
  Vector<Held> cut(staves);
  for (Whole bar = 0; bar < bars.size(); ++bar)
    for (Whole staff = 0; staff < staves; ++staff) {
      Held &tones = desk.tones[staff][bar];
      ::kept(tones, cut[staff]);
      if (tones.empty() && bars[bar].spare) continue;
      const Vector<Part> parts =
        drums ? struck(tones, bars[bar]) : parted(tones, bars[bar]);
      ::shortened(parts, bars[bar], cut[staff]);
      ::staffed(
        measures[bar], bars[bar], parts, desk.triplets[staff][bar],
        {staff, 0, false, drums});
    }
  return measures;
}
