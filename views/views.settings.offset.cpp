// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../control.hpp"
#include "../text.hpp"
#include "views.hpp"
#include "views.offset.hpp"
#include "views.settings.hpp"
#include "views.told.hpp"

namespace {
using namespace SOUND;
namespace MEASURE = SOUND::COMMANDS::MEASURE;
using MEASURE::End;

constexpr STRING::Hot KEY = "offset", FIELD = "settings.offset";
constexpr STRING::Hot DOOR = "settings.offset.measure";
constexpr STRING::Hot RUNNING = "settings.offset.measuring";
constexpr STRING::Hot HEARD = "told.offset.heard";
constexpr STRING::Hot SILENT = "told.offset.silent";
constexpr STRING::Hot UNEVEN = "told.offset.uneven";
constexpr STRING::Hot BUSY = "told.offset.busy";
constexpr STRING::Hot MUTE = "told.offset.mute";
constexpr STRING::Hot FIGURE = "{:.1f}";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";

constexpr Float EACH = Float(RATE) / 1000.0f, MOST = 1000.0f;

Whole runs = 0;

auto figure() -> String {
  return std::format(::FIGURE, VIEWS::OFFSET::kept() + 0.0f);
}

void ended(const MEASURE::Outcome &last) {
  if (last.end == End::BUSY) return VIEWS::TOLD::say(TEXT::get(::BUSY));
  if (last.end == End::MUTE) return VIEWS::TOLD::say(TEXT::get(::MUTE));
  if (last.end == End::UNEVEN) return VIEWS::TOLD::say(TEXT::get(::UNEVEN));
  if (last.end != End::HEARD) return VIEWS::TOLD::say(TEXT::get(::SILENT));
  VIEWS::OFFSET::keep(Float(last.frames) / ::EACH);
  VIEWS::TOLD::say(TEXT::fill(::HEARD, ::figure()));
}

}  // namespace

auto SOUND::VIEWS::OFFSET::kept() -> Float {
  return Float(CONTROL::offset()) / ::EACH;
}

void SOUND::VIEWS::OFFSET::settled() {
  const Float read = STRING::number<Float>(KEPT::get(::KEY));
  CONTROL::offset(
    Integer(std::round(std::clamp(read, -::MOST, ::MOST) * ::EACH)));
}

void SOUND::VIEWS::OFFSET::keep(Float milliseconds) {
  KEPT::put(::KEY, std::format(::FIGURE, milliseconds));
  settled();
  if (document() != GUI::NONE) stood(document());
}

void SOUND::VIEWS::OFFSET::stood(GUI::Handle page) {
  GUI::set(page, ::FIELD, GUI::Text{::figure()});
}

void SOUND::VIEWS::OFFSET::turned(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::DOOR)) MEASURE::start();
  if (GUI::GET::committed(page, ::FIELD))
    keep(STRING::number<Float>(GUI::GET::text(page, ::FIELD), kept()));
  const Flag on = MEASURE::running();
  GUI::set(page, ::DOOR, GUI::Text{TEXT::get(on ? ::RUNNING : ::DOOR)});
  GUI::set(page, ::DOOR, GUI::Style{on ? ::LIT : ::PLAIN});
}

void SOUND::VIEWS::OFFSET::measured() {
  const MEASURE::Outcome &last = MEASURE::outcome();
  if (last.runs != std::exchange(::runs, last.runs)) ::ended(last);
}
