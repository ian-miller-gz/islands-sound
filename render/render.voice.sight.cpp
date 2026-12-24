// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../transport.hpp"
#include "render.hpp"
#include "render.voice.hpp"
#include "render.voice.internal.hpp"

void SOUND::RENDER::VOICE::paced(Whole frames) {
  constexpr Whole SHARE = 8;
  const Whole rest = frames * PACE::SECOND / RATE / SHARE;
  if (call.head >= call.ended + rest)
    PACE::told(line, call.head, TRANSPORT::made());
}

auto SOUND::RENDER::VOICE::sight(Whole made) -> Sight {
  const Whole instant = PACE::instant();
  const Whole asked = PACE::count(line, PACE::framed(instant));
  const Flag known = standing() && asked != NONE;
  const Whole reach = made + ahead;
  const Whole lag = known && reach > asked ? reach - asked : 0;
  return {.instant = instant, .lag = std::min(lag, RATE)};
}

auto SOUND::RENDER::VOICE::heard(Whole made) -> Whole {
  const Whole due = PACE::due(line, made);
  return due == NONE ? NONE : due + ahead;
}
