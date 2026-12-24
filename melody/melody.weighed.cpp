// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float OCTAVE = 0.04f;
constexpr Whole KEPT = 8;

}  // namespace

auto SOUND::MELODY::weighed(Vector<Dip> found) -> Vector<Dip> {
  if (found.empty()) return found;
  const Float best = std::ranges::min(found, {}, &Dip::cost).cost;
  const Float top = found.front().pitch;
  for (Dip &dip : found) dip.cost += OCTAVE * (top - dip.pitch) / CLASSES;
  std::ranges::sort(found, {}, &Dip::cost);
  if (found.size() > KEPT) found.resize(KEPT);
  const Float shift = found.front().cost - best;
  for (Dip &dip : found) dip.cost = std::max(dip.cost - shift, 0.0f);
  return found;
}
