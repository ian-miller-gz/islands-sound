// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "wave.notes.hpp"
#include "../lane/lane.face.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;

constexpr Float MID = 0.5f;

auto valued(Float pitch, const WAVE::Band &band) -> Float {
  return band.high > band.low ? (pitch - band.low) / (band.high - band.low)
                              : ::MID;
}

void bars(
  const WAVE::Clip &clip, Float west, Float east, Vector<WAVE::Bar> &bars) {
  const WAVE::Source source = WAVE::source(clip);
  const Vector<WAVE::Sung> sung = WAVE::sung(source.clip);
  if (sung.empty()) return;
  const WAVE::Band band = WAVE::banded(sung);
  for (const WAVE::Sung &one : sung)
    for (Whole stood : TIMELINE::placed(source.clip, {one.found.at})) {
      const Whole at = clip.at + WAVE::spread(source, stood - clip.at);
      const Whole run = std::min(
        WAVE::spread(source, one.found.frames), clip.at + clip.frames - at);
      if (Float(at) > east || Float(at + run) < west) continue;
      bars.push_back(
        {at, run, Whole(std::lround(one.now)), ::valued(one.now, band),
         ::valued(one.was, band)});
    }
}

}  // namespace

auto SOUND::VIEWS::WAVE::notes(const Clip &clip) -> Vector<CONTOUR::Found> {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (clip.stock >= stocks.size()) return {};
  const Take &take = stocks[clip.stock].take;
  const Vector<CONTOUR::Found> *founds =
    CONTOUR::DESK::found({take.lanes, clip.ratio, clip.cents, take.unread});
  return founds == nullptr ? Vector<CONTOUR::Found>{} : *founds;
}

auto SOUND::VIEWS::WAVE::bars(Float west, Float east) -> Vector<Bar> {
  if (LANE::seen(laned()).notes == 0) return {};
  Vector<Bar> bars;
  for (const WAVE::Clip &clip : drawn()) ::bars(clip, west, east, bars);
  return bars;
}
