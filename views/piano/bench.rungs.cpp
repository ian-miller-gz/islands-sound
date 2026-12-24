// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <iterator>

#include "piano.bench.hpp"

namespace SOUND::VIEWS::ROLL::RUNGS {
namespace {
constexpr Whole WHOLE = 4;
constexpr Whole BAR = PULSES * WHOLE;
constexpr Rung RUNGS[] = {
  {BAR / 64, "1/64"},
  {BAR / 32 * 2 / 3, "1/32T"},
  {BAR / 32, "1/32"},
  {BAR / 16 * 2 / 3, "1/16T"},
  {BAR / 32 * 3 / 2, "1/32."},
  {BAR / 16, "1/16"},
  {BAR / 8 * 2 / 3, "1/8T"},
  {BAR / 16 * 3 / 2, "1/16."},
  {BAR / 8, "1/8"},
  {BAR / 4 * 2 / 3, "1/4T"},
  {BAR / 8 * 3 / 2, "1/8."},
  {BAR / 4, "1/4"},
  {BAR / 2 * 2 / 3, "1/2T"},
  {BAR / 4 * 3 / 2, "1/4."},
  {BAR / 2, "1/2"},
  {BAR / 2 * 3 / 2, "1/2."},
  {BAR, "1/1"}};
static_assert(std::size(RUNGS) == CLIMBED + 1);

constexpr STRING::Hot LEAD = "1/";
constexpr Float TRIPLET = 2.0f / 3.0f;
constexpr Float DOTTED = 1.5f;

auto apart(Float one, Float other) -> Float {
  return one > other ? one - other : other - one;
}

}  // namespace

auto spanned(const String &text) -> Float {
  const Whole lead = text.starts_with(LEAD) ? 2 : 0;
  char *rest = nullptr;
  const Whole count = std::strtoul(text.c_str() + lead, &rest, 10);
  if (count == 0) return 0.0f;
  const Float span = Float(BAR) / Float(count);
  if (*rest == 'T' || *rest == 't') return span * TRIPLET;
  return *rest == '.' ? span * DOTTED : span;
}

auto rung(Whole index) -> const Rung & {
  return RUNGS[std::min(index, CLIMBED)];
}

auto climbed(const String &text, Float held) -> Float {
  const Float pulses = spanned(text);
  if (pulses <= 0.0f) return held;
  Whole nearest = 0;
  for (Whole index = 1; index <= CLIMBED; ++index)
    if (
      apart(Float(RUNGS[index].pulses), pulses) <
      apart(Float(RUNGS[nearest].pulses), pulses))
      nearest = index;
  return Float(nearest);
}

}  // namespace SOUND::VIEWS::ROLL::RUNGS

void SOUND::VIEWS::ROLL::CELL::read(
  GUI::Handle page, STRING::Hot cell, const String &text) {
  if (GUI::GET::editing(page) == cell) return;
  GUI::set(page, cell, GUI::Text{text});
}

auto SOUND::VIEWS::ROLL::CELL::typed(GUI::Handle page, STRING::Hot cell)
  -> Flag {
  if (!GUI::GET::committed(page, cell)) return false;
  GUI::edit(page, "");
  return true;
}

auto SOUND::VIEWS::ROLL::CELL::meant(GUI::Handle page, STRING::Hot cell)
  -> Float {
  return std::strtof(GUI::GET::text(page, cell).c_str(), nullptr);
}
