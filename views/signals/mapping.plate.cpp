// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "signals.mapping.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BUTTON = "lane.map";
constexpr STRING::Hot BAND = "signals.tools";
constexpr STRING::Hot PANEL = "lane.mapping";
constexpr STRING::Hot ROWS = "lane.mapping.rows";
constexpr Float WIDE = 220.0f;
constexpr Float FRAME = 12.0f;
constexpr Float AIR = 4.0f;
constexpr Whole WINDOW = 12;

void seated(GUI::Handle page, Float tall) {
  const VIEWS::Hang hang = VIEWS::hung(page, ::BUTTON, tall, ::AIR);
  const GUI::Position home = GUI::GET::origin(page, ::BAND);
  GUI::set(page, ::PANEL, GUI::Extent{::WIDE, hang.deep});
  GUI::set(page, ::PANEL, GUI::Position{0.0f, hang.at - home.y});
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::hung() -> Flag {
  return GUI::GET::visibility(TOOLS::page(), ::PANEL);
}

void SOUND::VIEWS::SIGNALS::hang(const Vector<Offer> &rows) {
  const GUI::Handle page = TOOLS::page();
  const Float step =
    GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
  const Float deep = Float(std::min(rows.size(), ::WINDOW)) * step;
  ::seated(page, ::FRAME + deep);
  listing(::ROWS, rows);
}
