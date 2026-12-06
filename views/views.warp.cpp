// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.warp.hpp"

namespace {
using namespace SOUND;

constexpr Float MINUTE = 60.0f;

auto crossed(Float frame) -> Float {
  if (frame < 0.0f) return frame / VIEWS::WARP::local(0.0f);
  return Float(TRANSPORT::pulsed(Whole(frame)));
}

auto carried(Integer pulse) -> Integer {
  if (pulse < 0) return Integer(Float(pulse) * VIEWS::WARP::local(0.0f));
  return Integer(TRANSPORT::framed(Whole(pulse)));
}

}  // namespace

auto SOUND::VIEWS::WARP::local(Float frame) -> Float {
  const Whole at = frame <= 0.0f ? 0 : TRANSPORT::pulsed(Whole(frame));
  return Float(RATE) * ::MINUTE / (TRANSPORT::paced(at) * Float(PULSES));
}

auto SOUND::VIEWS::WARP::dressed(Ladder ladder, const Axis &axis)
  -> Vector<GUI::SAC::LADDER::Mark> {
  const Float west = ::crossed(axis.pan);
  const Float east = ::crossed(axis.pan + axis.seen);
  Vector<GUI::SAC::LADDER::Mark> marks = VIEWS::dressed(
    TRANSPORT::sections(), ladder, axis.scale * local(axis.pan), axis.crowd,
    west, east - west);
  for (GUI::SAC::LADDER::Mark &mark : marks) mark.at = ::carried(mark.at);
  return marks;
}

auto SOUND::VIEWS::WARP::snapped(Whole frame, Whole step) -> Whole {
  if (step == 0) return frame;
  return TRANSPORT::framed(
    TRANSPORT::snapped(TRANSPORT::pulsed(frame), step));
}

auto SOUND::VIEWS::WARP::floored(Whole frame, Whole step) -> Whole {
  if (step == 0) return frame;
  const Whole line = TRANSPORT::framed(
    TRANSPORT::snapped(TRANSPORT::pulsed(frame), step));
  if (line <= frame) return line;
  return TRANSPORT::framed(
    TRANSPORT::floored(TRANSPORT::pulsed(frame) - 1, step));
}

auto SOUND::VIEWS::WARP::ceiled(Whole frame, Whole step) -> Whole {
  if (step == 0) return frame;
  const Whole line = TRANSPORT::framed(
    TRANSPORT::snapped(TRANSPORT::pulsed(frame), step));
  if (line >= frame) return line;
  return TRANSPORT::framed(
    TRANSPORT::ceiled(TRANSPORT::pulsed(frame) + 1, step));
}

auto SOUND::VIEWS::WARP::carried(Whole at, Whole frames, Whole to) -> Whole {
  const Whole pulses =
    TRANSPORT::pulsed(at + frames) - TRANSPORT::pulsed(at);
  const Whole opens = TRANSPORT::pulsed(to);
  const Whole closes = TRANSPORT::framed(opens + pulses);
  if (closes <= to) return frames;
  const Whole lasts = closes - to;
  const Whole apart = lasts > frames ? lasts - frames : frames - lasts;
  return Float(apart) < local(Float(to)) ? frames : lasts;
}
