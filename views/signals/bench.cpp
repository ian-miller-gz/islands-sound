// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>

#include "../../transport.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

using VIEWS::SIGNALS::KEPT::BEAT;
using VIEWS::SIGNALS::KEPT::SNAP;

constexpr Whole WHOLE = 4;
constexpr Whole RUNGS[] = {32, 16, 8, 4, 2, 1};
constexpr Whole CLIMBED = sizeof(::RUNGS) / sizeof(::RUNGS[0]) - 1;
constexpr Float FINEST = 0.0f;
constexpr Whole LEAST = 1;
constexpr GUI::Dial::Graphic LETTERED = GUI::Dial::NONE;

VIEWS::WINDOWS::Each<VIEWS::Pool> pool;

auto rung(Whole index) -> Whole {
  return PULSES * ::WHOLE / ::RUNGS[std::min(index, ::CLIMBED)];
}

auto apart(Whole one, Whole other) -> Whole {
  return one > other ? one - other : other - one;
}

auto climbed(Whole denominator) -> Float {
  Whole nearest = 0;
  for (Whole index = 1; index <= ::CLIMBED; ++index)
    if (
      ::apart(::RUNGS[index], denominator) <
      ::apart(::RUNGS[nearest], denominator))
      nearest = index;
  return Float(nearest);
}

void shaped(GUI::Handle page) {
  GUI::set(
    page, ::SNAP,
    GUI::Dial{::FINEST, Float(::CLIMBED), ::BEAT, ::CLIMBED, ::LETTERED});
  if (VIEWS::absent(::pool())) VIEWS::SIGNALS::KEPT::forget();
}

void taken(GUI::Handle page) {
  if (!GUI::GET::committed(page, ::SNAP)) return;
  GUI::edit(page, "");
  GUI::set(
    page, ::SNAP,
    GUI::Value{::climbed(
      Whole(std::strtof(GUI::GET::text(page, ::SNAP).c_str(), nullptr)))});
}

}  // namespace

void SOUND::VIEWS::SIGNALS::bench() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::shaped(page);
  ::taken(page);
  KEPT::sync(page);
  if (GUI::GET::editing(page) == ::SNAP) return;
  GUI::set(
    page, ::SNAP,
    GUI::Text{std::format("1/{}", PULSES * ::WHOLE / division())});
}

auto SOUND::VIEWS::SIGNALS::division() -> Whole {
  return ::rung(Whole(KEPT::snap()));
}

auto SOUND::VIEWS::SIGNALS::grain() -> Whole {
  const Whole frames = TRANSPORT::framed(division());
  return frames > ::LEAST ? frames : ::LEAST;
}

auto SOUND::VIEWS::SIGNALS::stamped(Integer across) -> Whole {
  return across <= 0 ? 0 : Whole(across) * grain();
}

auto SOUND::VIEWS::SIGNALS::settled(Whole frames) -> Whole {
  return WARP::snapped(frames, division());
}

void SOUND::VIEWS::SIGNALS::bench(SHELL::Session &session) {
  session.print(
    std::format(
      "bench rung 1/{} grain {}", PULSES * ::WHOLE / division(), grain()));
}
