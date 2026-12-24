// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "piano.bench.hpp"

namespace SOUND::VIEWS::ROLL {
namespace {
using CELL::meant;
using CELL::read;
using CELL::typed;
using KEPT::BEAT;
using KEPT::FORTE;
using KEPT::LENGTH;
using KEPT::LOUD;
using KEPT::SHORTEST;
using KEPT::SNAP;
using RUNGS::CLIMBED;
using RUNGS::climbed;
using RUNGS::rung;

constexpr STRING::Hot TOGGLE = "piano.bench.snapping";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

constexpr Float FINEST = 0.0f;
constexpr Float LONGEST = 16.0f;
constexpr Float SOFTEST = 1.0f;

constexpr GUI::Dial::Graphic LETTERED = GUI::Dial::NONE;
constexpr GUI::Dial::Graphic DRAWN = GUI::Dial::BAR;
constexpr Whole SMOOTH = 0;

VIEWS::WINDOWS::Each<Flag> primed;
VIEWS::WINDOWS::Each<Whole> born;
VIEWS::WINDOWS::Each<Flag> loosened;

void shaped(GUI::Handle page) {
  if (VIEWS::reborn(born())) primed() = false;
  GUI::set(
    page, SNAP, GUI::Dial{FINEST, Float(CLIMBED), BEAT, CLIMBED, LETTERED});
  GUI::set(
    page, LENGTH,
    GUI::Dial{
      SHORTEST, LONGEST, SHORTEST, Whole(LONGEST - SHORTEST), LETTERED});
  GUI::set(
    page, LOUD, GUI::Dial{SOFTEST, VIEWS::ROLL::FULL, FORTE, SMOOTH, DRAWN});
  if (primed()) return;
  KEPT::forget();
  primed() = true;
}

void taken(GUI::Handle page) {
  if (typed(page, SNAP))
    GUI::set(
      page, SNAP,
      GUI::Value{
        climbed(GUI::GET::text(page, SNAP), GUI::GET::value(page, SNAP))});
  if (GUI::GET::clicked(page, TOGGLE)) loosened() = !loosened();
  GUI::set(page, TOGGLE, GUI::Style{loosened() ? PLAIN : MARKED});
  if (typed(page, LENGTH))
    GUI::set(
      page, LENGTH,
      GUI::Value{RUNGS::counted(
        GUI::GET::text(page, LENGTH), bench().snap,
        GUI::GET::value(page, LENGTH))});
  if (typed(page, LOUD)) GUI::set(page, LOUD, GUI::Value{meant(page, LOUD)});
}

}  // namespace

void dials() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  shaped(page), taken(page);
  KEPT::sync(page);
  const Bench held = bench();
  read(page, SNAP, rung(Whole(KEPT::values().snap)).name);
  read(page, LENGTH, RUNGS::lasting(held.snap * held.length));
  read(page, LOUD, std::format("{:.0f}", held.loud));
}

auto bench() -> Bench {
  const KEPT::Values &held = KEPT::values();
  return {
    .snap = rung(Whole(held.snap)).pulses,
    .length = std::max(Whole(SHORTEST), Whole(held.length)),
    .loud = held.loud,
    .free = loosened()};
}

void dials(SHELL::Session &session) {
  const Bench held = bench();
  session.print(
    std::format(
      "bench snap {} length {} loud {:g}{}", held.snap, held.length, held.loud,
      held.free ? " free" : ""));
}

}  // namespace SOUND::VIEWS::ROLL
