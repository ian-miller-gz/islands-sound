// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "../views.warp.hpp"
#include "arrangement.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SECONDS = 60;
constexpr Whole MINUTES = 60;
constexpr Whole TENTH = 10;
constexpr Whole COARSER = 2;
constexpr Whole FINEST = 8;
constexpr Float WIDE = 60.0f;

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
  const Whole hours = minutes / ::MINUTES;
  if (hours == 0) return TRANSPORT::clocked(frames / RATE);
  return std::format("{}:{:02}:00", hours, minutes % ::MINUTES);
}

auto timed() -> Vector<GUI::SAC::LADDER::Rung> {
  const Whole minute = ::SECONDS * RATE;
  return {
    {minute, ::MINUTE, ::clocked},
    {::TENTH * minute, ::TEN, ::clocked},
    {::MINUTES * minute, ::HOUR, ::clocked}};
}

auto roomed() -> Float {
  const Whole hour = ::MINUTES * ::SECONDS * RATE;
  const Float crowd = VIEWS::ARRANGEMENT::CROWD;
  return VIEWS::ARRANGEMENT::seen().to < hour ? crowd : std::max(crowd, ::WIDE);
}

struct Stood {
  GUI::SAC::LADDER::Rung frames;
  Whole pulses = 0;
};

auto stood() -> ::Stood {
  const Vector<GUI::SAC::LADDER::Rung> musical =
    VIEWS::ARRANGEMENT::RUNGS::ladder(VIEWS::ARRANGEMENT::opening());
  const Float grain =
    VIEWS::ARRANGEMENT::scaled() / Float(VIEWS::ARRANGEMENT::GRAIN);
  for (const GUI::SAC::LADDER::Rung &one : musical)
    if (const Whole span = VIEWS::ARRANGEMENT::RUNGS::framed(one.span);
        Float(span) * grain >= VIEWS::ARRANGEMENT::CROWD)
      return {{span, one.name, one.stated}, one.span};
  return {GUI::SAC::LADDER::climb(::timed(), grain, ::roomed()), 0};
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::RUNGS::local() -> Float {
  return WARP::local(AXIS::west(axis()) * Float(GRAIN));
}

auto SOUND::VIEWS::ARRANGEMENT::RUNGS::ladder(const TRANSPORT::Section &one)
  -> Vector<GUI::SAC::LADDER::Rung> {
  Vector<GUI::SAC::LADDER::Rung> rungs;
  const Float minute = Float(::SECONDS * RATE) / local();
  for (Whole parts = ::FINEST; parts > 1; parts /= ::COARSER)
    if (one.beat / parts > 0 && one.beat % parts == 0)
      rungs.push_back({one.beat / parts, ::PARTS, ::barred});
  for (Whole span = one.beat; span > 0 && span < one.bar && one.bar % span == 0;
       span *= ::COARSER)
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
