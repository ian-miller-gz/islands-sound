// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../timeline.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace RATIO = TIMELINE::RATIO;

constexpr Integer SHORTEST = 1;

auto over(const WAVE::Clip &clip, GUI::Position at) -> Flag {
  const GUI::Extent seat = WAVE::handled();
  const Float east = Float(clip.at + clip.frames);
  const Float south = WAVE::deep();
  return at.x >= east - seat.w && at.x <= east && at.y >= south - seat.h &&
         at.y <= south;
}

auto grasped(const Vector<WAVE::Clip> &seated, GUI::Position at) -> Whole {
  for (Whole row = 0; row < seated.size(); ++row)
    if (WAVE::shown(seated[row]) && ::over(seated[row], at)) return row;
  return NONE;
}

auto drawn(const WAVE::Clip &clip, Float travel) -> WAVE::Clip {
  const Integer frames =
    std::max(::SHORTEST, Integer(clip.frames) + Integer(std::lround(travel)));
  return RATIO::drawn(clip, Whole(frames));
}

}  // namespace

auto SOUND::VIEWS::WAVE::stretch(
  const Vector<Clip> &seated, const GUI::SAC::STROKE::Gesture &gesture)
  -> Held {
  const Whole row = ::grasped(seated, gesture.from.at);
  if (row == NONE) return {};
  const Clip &was = seated[row];
  const Clip now = gesture.dragged ? ::drawn(was, travelled(gesture)) : was;
  return {RATIO::WORD, row, was, now, now.frames != was.frames};
}
