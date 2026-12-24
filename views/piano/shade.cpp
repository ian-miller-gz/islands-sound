// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "piano.loudness.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot STEM = "shade";
constexpr STRING::Hot KIND = "button";
constexpr STRING::Hot DRESS = "noteshade";
constexpr Float STILL = 0.0f;
constexpr Float SPARE = 1.0f;
constexpr Float SPREAD = SPARE + SPARE + 1.0f;

auto named(const String &board) -> String { return board + "." + ::STEM; }

void bare(const String &board) {
  const GUI::Handle page = VIEWS::document();
  if (GUI::GET::visibility(page, ::named(board).c_str()))
    BOARDS::drop(page, ::named(board));
}

void stand(GUI::Handle page, const String &board) {
  const String id = ::named(board);
  if (GUI::GET::visibility(page, id.c_str())) return;
  BOARDS::place(page, board.c_str(), ::KIND, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::DRESS});
  GUI::set(page, id.c_str(), GUI::Depth{ROLL::SHADE});
}

void lay(const String &board) {
  const GUI::Handle page = VIEWS::document();
  ::stand(page, board);
  const String id = ::named(board);
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(page, board.c_str());
  const GUI::NGA::Zoom zoom = GUI::NGA::GET::zoom(page, board.c_str());
  if (zoom.value <= ::STILL || zoom.down <= ::STILL) return;
  const GUI::Extent seen = GUI::GET::measured(page, board.c_str());
  const Float wide = seen.w / zoom.value, deep = seen.h / zoom.down;
  GUI::set(
    page, id.c_str(),
    GUI::Position{pan.x - wide * ::SPARE, pan.y - deep * ::SPARE});
  GUI::set(page, id.c_str(), GUI::Extent{wide * ::SPREAD, deep * ::SPREAD});
}

}  // namespace

void SOUND::VIEWS::ROLL::shade() {
  if (!MODE::editing()) return SHED::shade();
  ::lay(board());
  if (LOUDNESS::GET::opened()) return ::lay(LOUDNESS::STRIP);
  ::bare(LOUDNESS::STRIP);
}

void SOUND::VIEWS::ROLL::SHED::shade() {
  ::bare(board());
  ::bare(LOUDNESS::STRIP);
}
