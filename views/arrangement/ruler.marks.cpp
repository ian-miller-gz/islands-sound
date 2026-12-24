// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../score.hpp"
#include "../../transport.hpp"
#include "../views.warp.hpp"
#include "arrangement.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SPARE = 3;

auto opened() -> Whole {
  return TRANSPORT::pulsed(VIEWS::AXIS::opened(VIEWS::ARRANGEMENT::axis()));
}

auto dressed(Float seen) -> Vector<GUI::SAC::LADDER::Mark> {
  namespace ARRANGEMENT = VIEWS::ARRANGEMENT;
  VIEWS::WARP::Axis axis =
    VIEWS::AXIS::warped(ARRANGEMENT::axis(), ARRANGEMENT::CROWD);
  axis.seen = seen * Float(ARRANGEMENT::GRAIN);
  if (ARRANGEMENT::step() == 0)
    return GUI::SAC::LADDER::dress(ARRANGEMENT::rung(), 0, axis.pan, axis.seen);
  return VIEWS::WARP::dressed(ARRANGEMENT::RUNGS::ladder, axis);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::RUNGS::framed(Whole pulses) -> Whole {
  return SCORE::framed(pulses, TRANSPORT::paced(::opened()));
}

auto SOUND::VIEWS::ARRANGEMENT::beat() -> Whole {
  return RUNGS::framed(opening().beat);
}

auto SOUND::VIEWS::ARRANGEMENT::opening() -> TRANSPORT::Section {
  return VIEWS::standing(TRANSPORT::sections(), ::opened());
}

auto SOUND::VIEWS::ARRANGEMENT::bar() -> Whole {
  return RUNGS::framed(opening().bar);
}

auto SOUND::VIEWS::ARRANGEMENT::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  return ::dressed(window());
}

auto SOUND::VIEWS::ARRANGEMENT::spread() -> Float {
  return GUI::GET::measured(document(), strip().c_str()).w;
}

auto SOUND::VIEWS::ARRANGEMENT::seated() -> Vector<GUI::SAC::LADDER::Mark> {
  const Vector<GUI::SAC::LADDER::Mark> shown = marks();
  const Whole most = Whole(spread() / CROWD) + ::SPARE;
  if (shown.size() >= most) return shown;
  const Whole whole = shown.size() > ::SPARE ? shown.size() - ::SPARE : 1;
  Vector<GUI::SAC::LADDER::Mark> wide =
    ::dressed(window() * Float(most) / Float(whole));
  if (wide.size() > most) wide.resize(most);
  return wide;
}
