// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.letters.hpp"
#include "signals.rail.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot RULER = "signals.ruler";
constexpr Float RESTING = 32.0f;
constexpr Float WIDEST = 128.0f;
constexpr Float LETTER = 12.0f;
constexpr Float RIMS = 10.0f;

auto wide() -> Float {
  Whole letters = 0;
  for (const String &name : VIEWS::SIGNALS::choices())
    letters = std::max(letters, UNICODE::columns(name));
  const Float run =
    Float(letters) * VIEWS::LETTERS::ADVANCE * ::LETTER + ::RIMS;
  return std::clamp(run, ::RESTING, ::WIDEST);
}

void moved(GUI::Handle page, const String &id, Float west) {
  GUI::Position at = GUI::GET::position(page, id.c_str());
  if (at.x == west) return;
  at.x = west;
  GUI::set(page, id.c_str(), at);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::RAIL::chosen() -> Vector<Whole> {
  const Whole count = choices().size();
  Vector<Whole> values;
  for (Whole step = 0; count > 1 && step < count; ++step)
    values.push_back(FULL * step / (count - 1));
  return values;
}

auto SOUND::VIEWS::SIGNALS::RAIL::said(Whole value) -> String {
  const Vector<Whole> values = chosen();
  const auto at = std::ranges::find(values, value);
  return at == values.end() ? String() : choices()[Whole(at - values.begin())];
}

void SOUND::VIEWS::SIGNALS::RAIL::fit(GUI::Handle page) {
  const Float run = ::wide();
  GUI::Extent size = GUI::GET::extent(page, column().c_str());
  if (size.w == run) return;
  size.w = run;
  GUI::set(page, column().c_str(), size);
  ::moved(page, ::RULER, run);
  ::moved(page, board(), run);
}
