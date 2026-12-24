// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "contour.hpp"

namespace {
using namespace SOUND;

constexpr Float CENTS = 100.0f;

auto found(const MELODY::Sung &note) -> CONTOUR::Found {
  const Float pitch = std::round(note.pitch);
  return {
    .at = note.at,
    .frames = note.frames,
    .pitch = Whole(pitch),
    .cents = Integer(std::lround((note.pitch - pitch) * CENTS))};
}

}  // namespace

auto SOUND::CONTOUR::read(const Take &take, MELODY::Watch watch)
  -> Vector<Found> {
  Vector<Found> founds;
  for (const MELODY::Sung &note : MELODY::read(take.lanes, watch).notes)
    founds.push_back(::found(note));
  return founds;
}
