// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../timeline.hpp"
#include "../views.pull.hpp"
#include "wave.held.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;

constexpr Float EVEN = 1.0f;

VIEWS::Sided<WAVE::Held> holding;

}  // namespace

void SOUND::VIEWS::WAVE::hold(const Held &held) {
  ::holding() = held;
  PULL::lend(board(), {laned(), held.row, held.now});
}

auto SOUND::VIEWS::WAVE::held() -> const Held & { return ::holding(); }

auto SOUND::VIEWS::WAVE::stretching() -> Flag {
  return held().row != NONE && String(held().act) == TIMELINE::RATIO::WORD;
}

auto SOUND::VIEWS::WAVE::drawn() -> Vector<Clip> {
  Vector<Clip> seated = placed();
  if (held().row < seated.size()) seated[held().row] = held().now;
  return seated;
}

auto SOUND::VIEWS::WAVE::source(const Clip &drawn) -> Source {
  if (!stretching()) return {drawn};
  const Clip &now = held().now, &was = held().was;
  if (
    drawn.stock != now.stock || drawn.at != now.at ||
    drawn.ratio != now.ratio || now.frames == 0)
    return {drawn};
  return {was, Float(was.frames) / Float(now.frames)};
}

auto SOUND::VIEWS::WAVE::paced(const Source &source, Whole frames) -> Whole {
  if (source.pace == ::EVEN) return frames;
  return Whole(std::lround(Float(frames) * source.pace));
}

auto SOUND::VIEWS::WAVE::spread(const Source &source, Whole frames) -> Whole {
  if (source.pace == ::EVEN) return frames;
  return Whole(std::lround(Float(frames) / source.pace));
}

auto SOUND::VIEWS::WAVE::stroke() -> GUI::SAC::STROKE::Gesture {
  const String id = board();
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (gesture.standing) PULL::stand(id);
  return PULL::abandoned(id) ? GUI::SAC::STROKE::Gesture{} : gesture;
}

auto SOUND::VIEWS::WAVE::travelled(const GUI::SAC::STROKE::Gesture &gesture)
  -> Float {
  return gesture.dragged ? gesture.to.at.x - gesture.from.at.x : ORIGIN;
}
