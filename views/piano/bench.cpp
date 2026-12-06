// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>

#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {
namespace {
constexpr STRING::Hot SNAP = "piano.bench.snap";
constexpr STRING::Hot LENGTH = "piano.bench.length";
constexpr STRING::Hot LOUD = "piano.bench.loud";

constexpr STRING::Hot TOGGLE = "piano.bench.snapping";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

constexpr Whole WHOLE = 4;
constexpr Whole BAR = PULSES * WHOLE;
struct Rung {
  Whole pulses = 0;
  STRING::Hot name = "";
};
constexpr Rung RUNGS[] = {
  {BAR / 64, "1/64"},         {BAR / 32 * 2 / 3, "1/32T"},
  {BAR / 32, "1/32"},         {BAR / 16 * 2 / 3, "1/16T"},
  {BAR / 32 * 3 / 2, "1/32."}, {BAR / 16, "1/16"},
  {BAR / 8 * 2 / 3, "1/8T"},  {BAR / 16 * 3 / 2, "1/16."},
  {BAR / 8, "1/8"},           {BAR / 4 * 2 / 3, "1/4T"},
  {BAR / 8 * 3 / 2, "1/8."},  {BAR / 4, "1/4"},
  {BAR / 2 * 2 / 3, "1/2T"},  {BAR / 4 * 3 / 2, "1/4."},
  {BAR / 2, "1/2"},           {BAR / 2 * 3 / 2, "1/2."},
  {BAR, "1/1"}};
constexpr Whole CLIMBED = sizeof(RUNGS) / sizeof(RUNGS[0]) - 1;
constexpr Float FINEST = 0.0f;
constexpr Float BEAT = 11.0f;
constexpr STRING::Hot LEAD = "1/";
constexpr Float TRIPLET = 2.0f / 3.0f;
constexpr Float DOTTED = 1.5f;
constexpr Float SHORTEST = 1.0f;
constexpr Float LONGEST = 16.0f;

constexpr Float SOFTEST = 1.0f;
constexpr Float FORTE = 100.0f;

constexpr GUI::Dial::Graphic LETTERED = GUI::Dial::NONE;
constexpr GUI::Dial::Graphic DRAWN = GUI::Dial::BAR;
constexpr Whole SMOOTH = 0;

VIEWS::Sided<Flag> stood;
VIEWS::Sided<Whole> born;
Flag loosened = false;
auto standing() -> Flag { return stood(); }

auto rung(Whole index) -> const Rung & {
  return RUNGS[std::min(index, CLIMBED)];
}

auto apart(Float one, Float other) -> Float {
  return one > other ? one - other : other - one;
}

auto meant(const String &text) -> Float {
  const Whole lead = text.starts_with(LEAD) ? 2 : 0;
  char *rest = nullptr;
  const Whole count = std::strtoul(text.c_str() + lead, &rest, 10);
  if (count == 0) return 0.0f;
  const Float span = Float(BAR) / Float(count);
  if (*rest == 'T' || *rest == 't') return span * TRIPLET;
  return *rest == '.' ? span * DOTTED : span;
}

auto climbed(const String &text, Float held) -> Float {
  const Float pulses = meant(text);
  if (pulses <= 0.0f) return held;
  Whole nearest = 0;
  for (Whole index = 1; index <= CLIMBED; ++index)
    if (
      apart(Float(RUNGS[index].pulses), pulses) <
      apart(Float(RUNGS[nearest].pulses), pulses))
      nearest = index;
  return Float(nearest);
}

void read(GUI::Handle page, STRING::Hot cell, const String &text) {
  if (GUI::GET::editing(page) == cell) return;
  GUI::set(page, cell, GUI::Text{text});
}

auto typed(GUI::Handle page, STRING::Hot cell) -> Flag {
  if (!GUI::GET::committed(page, cell)) return false;
  GUI::edit(page, "");
  return true;
}

auto meant(GUI::Handle page, STRING::Hot cell) -> Float {
  return std::strtof(GUI::GET::text(page, cell).c_str(), nullptr);
}

void shaped(GUI::Handle page) {
  if (VIEWS::reborn(born())) stood() = false;
  GUI::set(
    page, SNAP, GUI::Dial{FINEST, Float(CLIMBED), BEAT, CLIMBED, LETTERED});
  GUI::set(
    page, LENGTH,
    GUI::Dial{
      SHORTEST, LONGEST, SHORTEST, Whole(LONGEST - SHORTEST), LETTERED});
  GUI::set(
    page, LOUD, GUI::Dial{SOFTEST, VIEWS::ROLL::FULL, FORTE, SMOOTH, DRAWN});
  if (stood()) return;
  GUI::set(page, SNAP, GUI::Value{BEAT});
  GUI::set(page, LENGTH, GUI::Value{SHORTEST});
  GUI::set(page, LOUD, GUI::Value{FORTE});
  stood() = true;
}

void taken(GUI::Handle page) {
  if (typed(page, SNAP))
    GUI::set(
      page, SNAP,
      GUI::Value{
        climbed(GUI::GET::text(page, SNAP), GUI::GET::value(page, SNAP))});
  if (GUI::GET::clicked(page, TOGGLE)) loosened = !loosened;
  GUI::set(page, TOGGLE, GUI::Style{loosened ? PLAIN : MARKED});
  if (typed(page, LENGTH))
    GUI::set(page, LENGTH, GUI::Value{meant(page, LENGTH)});
  if (typed(page, LOUD)) GUI::set(page, LOUD, GUI::Value{meant(page, LOUD)});
}

}  // namespace

void dials() {
  const GUI::Handle page = document();
  shaped(page);
  taken(page);
  const Bench held = bench();
  read(page, SNAP, rung(Whole(GUI::GET::value(page, SNAP))).name);
  read(page, LENGTH, std::format("{}", held.length));
  read(page, LOUD, std::format("{:.0f}", held.loud));
}

auto bench() -> Bench {
  if (!standing())
    return {rung(Whole(BEAT)).pulses, Whole(SHORTEST), FORTE, loosened};
  const GUI::Handle page = document();
  return {
    .snap = rung(Whole(GUI::GET::value(page, SNAP))).pulses,
    .length = std::max(Whole(SHORTEST), Whole(GUI::GET::value(page, LENGTH))),
    .loud = GUI::GET::value(page, LOUD),
    .free = loosened};
}

void dials(SHELL::Session &session) {
  const Bench held = bench();
  session.print(std::format(
    "bench snap {} length {} loud {:g}{}", held.snap, held.length, held.loud,
    held.free ? " free" : ""));
}

}  // namespace SOUND::VIEWS::ROLL
