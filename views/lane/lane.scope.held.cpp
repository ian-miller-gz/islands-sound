// SPDX-License-Identifier: AGPL-3.0-or-later
#include "lane.internal.hpp"

namespace {
using namespace SOUND;

struct Pinned {
  String track, lane;
  Whole clip = NONE;
};

VIEWS::Sided<Pinned> pinned;

auto own(const VIEWS::LANE::Face &one) -> Flag {
  return ::pinned().track == one.key() && ::pinned().lane == one.lane;
}

}  // namespace

void SOUND::VIEWS::LANE::settle() {
  const Face *one = held();
  if (one != nullptr && !::own(*one)) pin(*one, one->clip);
}

void SOUND::VIEWS::LANE::pin(const Face &one, Whole clip) {
  for (::Pinned &each : ::pinned.each)
    if (each.track == one.key() && each.lane == one.lane) each.clip = clip;
  ::pinned() = {one.key(), one.lane, clip};
}

void SOUND::VIEWS::LANE::unpin() { ::pinned = VIEWS::Sided<::Pinned>{}; }

void SOUND::VIEWS::LANE::unpin(const Face &one) {
  for (::Pinned &each : ::pinned.each)
    if (each.track == one.key() && each.lane == one.lane) each.clip = NONE;
}

auto SOUND::VIEWS::LANE::scoped(const Face &one) -> Whole {
  return ::own(one) ? ::pinned().clip : one.clip;
}
