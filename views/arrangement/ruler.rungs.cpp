// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "../views.warp.hpp"
#include "arrangement.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SECONDS = 60;
constexpr Whole TENTH = 10;
constexpr Whole COARSER = 2;
constexpr Whole FINEST = 8;

constexpr STRING::Hot PARTS = "division";
constexpr STRING::Hot BEATS = "beat";
constexpr STRING::Hot BARS = "bar";
constexpr STRING::Hot MINUTE = "minute";
constexpr STRING::Hot TEN = "ten";
constexpr STRING::Hot HOUR = "hour";

auto barred(Whole pulses) -> String {
  return VIEWS::numbered(TRANSPORT::sections(), Integer(pulses));
}

auto clocked(Whole frames) -> String {
  const Whole minutes = frames / (::SECONDS * RATE);
  return std::format("{}:{:02}", minutes / ::SECONDS, minutes % ::SECONDS);
}

auto west() -> Float {
  return GUI::NGA::GET::pan(
           VIEWS::document(), VIEWS::ARRANGEMENT::board().c_str())
    .x;
}

auto scale() -> Float {
  return GUI::NGA::GET::zoom(
           VIEWS::document(), VIEWS::ARRANGEMENT::board().c_str())
    .value;
}

auto framed(Whole pulses) -> Whole {
  return Whole(Float(pulses) * VIEWS::ARRANGEMENT::RUNGS::local());
}

struct Stood {
  GUI::SAC::LADDER::Rung frames;
  Whole pulses = 0;
};

auto stood() -> ::Stood {
  const Vector<GUI::SAC::LADDER::Rung> musical =
    VIEWS::ARRANGEMENT::RUNGS::ladder(VIEWS::ARRANGEMENT::opening());
  Vector<GUI::SAC::LADDER::Rung> rungs;
  for (const GUI::SAC::LADDER::Rung &one : musical)
    rungs.push_back({::framed(one.span), one.name, one.stated});
  const Whole minute = ::SECONDS * RATE;
  rungs.push_back({minute, ::MINUTE, ::clocked});
  rungs.push_back({::TENTH * minute, ::TEN, ::clocked});
  rungs.push_back({::SECONDS * minute, ::HOUR, ::clocked});
  const GUI::SAC::LADDER::Rung chosen = GUI::SAC::LADDER::climb(
    rungs, ::scale() / Float(VIEWS::ARRANGEMENT::GRAIN),
    VIEWS::ARRANGEMENT::CROWD);
  for (Whole at = 0; at < musical.size(); ++at)
    if (rungs[at].span == chosen.span) return {chosen, musical[at].span};
  return {chosen, 0};
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::RUNGS::local() -> Float {
  return WARP::local(::west() * Float(GRAIN));
}

auto SOUND::VIEWS::ARRANGEMENT::RUNGS::ladder(const TRANSPORT::Section &one)
  -> Vector<GUI::SAC::LADDER::Rung> {
  Vector<GUI::SAC::LADDER::Rung> rungs;
  const Float minute = Float(::SECONDS * RATE) / local();
  for (Whole parts = ::FINEST; parts > 1; parts /= ::COARSER)
    if (one.beat / parts > 0 && one.beat % parts == 0)
      rungs.push_back({one.beat / parts, ::PARTS, ::barred});
  for (Whole span = one.beat;
       span > 0 && span < one.bar && one.bar % span == 0; span *= ::COARSER)
    rungs.push_back({span, ::BEATS, ::barred});
  for (Whole span = one.bar; span > 0 && Float(span) < minute;
       span *= ::COARSER)
    rungs.push_back({span, ::BARS, ::barred});
  return rungs;
}

auto SOUND::VIEWS::ARRANGEMENT::rung() -> GUI::SAC::LADDER::Rung {
  return ::stood().frames;
}

auto SOUND::VIEWS::ARRANGEMENT::step() -> Whole { return ::stood().pulses; }
