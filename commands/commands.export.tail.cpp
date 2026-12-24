// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../master.hpp"
#include "../score.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;

constexpr Whole ROOMS[] = {RATE * 10, RATE * 60};
constexpr Whole PAD = RATE / 100;
constexpr Float QUIET = 0.0001f;

auto audible(const Vector<Vector<Float>> &lanes, Whole least) -> Whole {
  Whole last = least;
  for (const Vector<Float> &lane : lanes)
    for (Whole frame = lane.size(); frame > last; --frame)
      if (std::fabs(lane[frame - 1]) > ::QUIET) {
        last = frame;
        break;
      }
  return last;
}

void cut(Vector<Vector<Float>> &lanes, Whole frames) {
  for (Vector<Float> &lane : lanes)
    if (lane.size() > frames) lane.resize(frames);
}

auto ringing(
  const Vector<MASTER::Source> &sources, Whole from, Whole frames,
  Vector<Vector<Float>> &lanes) -> Flag {
  for (Whole room = 0; room < COMMANDS::TAIL::ROOMS; ++room) {
    const Whole span = frames + COMMANDS::TAIL::room(room, false);
    if (!MASTER::bounce(sources, from, span, lanes)) return false;
    if (COMMANDS::TAIL::rung(lanes, frames, room, false)) return true;
  }
  return true;
}

auto bounded() -> Flag {
  return TRANSPORT::held().ends.to > TRANSPORT::held().ends.from;
}

}  // namespace

auto SOUND::COMMANDS::TAIL::bounded() -> Flag { return ::bounded(); }

auto SOUND::COMMANDS::TAIL::room(Whole index, Flag bounded) -> Whole {
  return bounded ? 0 : ::ROOMS[std::min(index, TAIL::ROOMS - 1)];
}

auto SOUND::COMMANDS::TAIL::rung(
  Vector<Vector<Float>> &lanes, Whole frames, Whole index, Flag bounded)
  -> Flag {
  if (bounded) return true;
  const Whole last = ::audible(lanes, frames);
  if (last + ::PAD >= frames + room(index, false))
    return index + 1 >= TAIL::ROOMS;
  ::cut(lanes, last == frames ? frames : last + ::PAD);
  return true;
}

auto SOUND::COMMANDS::spanned() -> Span {
  const Setting &setting = TRANSPORT::held();
  if (!::bounded()) return {0, TIMELINE::ended()};
  return {
    SCORE::framed(setting.ends.from, setting.tempos),
    SCORE::framed(setting.ends.to, setting.tempos)};
}

auto SOUND::COMMANDS::bounced(
  const Vector<MASTER::Source> &sources, Span span,
  Vector<Vector<Float>> &lanes) -> Flag {
  const Whole frames = span.to - span.from;
  if (::bounded()) return MASTER::bounce(sources, span.from, frames, lanes);
  return ::ringing(sources, span.from, frames, lanes);
}
