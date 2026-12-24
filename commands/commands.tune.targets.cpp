// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <limits>

#include "../transport.hpp"
#include "commands.tune.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;
using ARRANGEMENT::TRACK::LANE::Tune;

constexpr Float CENT = Float(TIMELINE::SHIFT::SEMITONE);

auto nearest(const Key &key, Float sung) -> Float {
  const Integer middle = Integer(std::lround(sung));
  Float best = Float(middle), gap = std::numeric_limits<Float>::max();
  for (Integer pitch = middle - Integer(CLASSES);
       pitch <= middle + Integer(CLASSES); ++pitch)
    if (
      pitch >= 0 && SCORE::degree(key, Whole(pitch)) != NONE &&
      std::abs(Float(pitch) - sung) < gap) {
      best = Float(pitch);
      gap = std::abs(best - sung);
    }
  return best;
}

auto sourced(Whole frames, const Clip &clip) -> Whole {
  return Whole(std::lround(Float(frames) / clip.ratio));
}

auto founds(const Clip &plain) -> Vector<CONTOUR::Found> {
  const Vector<CONTOUR::Found> *kept =
    CONTOUR::DESK::kept(COMMANDS::TUNE::sourced(plain));
  if (kept != nullptr) return *kept;
  const TIMELINE::Derived source = TIMELINE::derive(plain.stock, plain);
  return source.take == nullptr ? Vector<CONTOUR::Found>{}
                                : CONTOUR::read(*source.take);
}

}  // namespace

auto SOUND::COMMANDS::TUNE::tunes(const Clip &plain, Float strength)
  -> Vector<Tune> {
  Vector<Tune> tunes;
  for (const CONTOUR::Found &found : ::founds(plain)) {
    const Vector<Whole> places = TIMELINE::placed(plain, {found.at});
    if (places.empty()) continue;
    const Key key = TRANSPORT::keyed(TRANSPORT::pulsed(places.front()));
    const Float sung = Float(found.pitch) + Float(found.cents) / ::CENT;
    const Integer cents =
      Integer(std::lround((::nearest(key, sung) - sung) * ::CENT * strength));
    if (cents != 0)
      tunes.push_back(
        {::sourced(found.at, plain), ::sourced(found.frames, plain), cents});
  }
  return tunes;
}
