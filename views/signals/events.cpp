// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/nga.hpp>

#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "signals.events.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
namespace EVENTS = SOUND::VIEWS::SIGNALS::EVENTS;

constexpr Float DEEP = 40.0f;
constexpr Float ORIGIN = 0.0f;
constexpr Float FLAT = 1.0f;

constexpr Whole ACROSS = GUI::EDGE::LEFT | GUI::EDGE::RIGHT | GUI::EDGE::TOP;

void inset(GUI::Handle page, Flag open) {
  const String board = SIGNALS::board();
  GUI::set(page, EVENTS::STRIP, GUI::Visibility{open});
  if (!open) {
    GUI::set(page, board.c_str(), GUI::Stretch{GUI::EDGE::FILL});
    GUI::set(page, board.c_str(), GUI::Extent{::ORIGIN, ::ORIGIN});
    return;
  }
  const Float whole = GUI::GET::measured(page, board.c_str()).h +
                      GUI::GET::room(page, board.c_str()).south;
  GUI::set(page, board.c_str(), GUI::Stretch{::ACROSS});
  GUI::set(page, board.c_str(), GUI::Extent{::ORIGIN, whole - ::DEEP});
}

void viewed(GUI::Handle page) {
  const String board = SIGNALS::board();
  const Float run = GUI::GET::measured(page, board.c_str()).w;
  if (GUI::GET::measured(page, EVENTS::STRIP).w != run)
    GUI::set(page, EVENTS::STRIP, GUI::Extent{run, ::DEEP});
  const Float across = SIGNALS::scaled();
  const Float x = GUI::NGA::GET::pan(page, board.c_str()).x;
  const GUI::NGA::Zoom zoom = GUI::NGA::GET::zoom(page, EVENTS::STRIP);
  if (zoom.value != across || zoom.down != ::FLAT)
    GUI::NGA::set(page, EVENTS::STRIP, GUI::NGA::Zoom{across, ::FLAT});
  if (GUI::NGA::GET::pan(page, EVENTS::STRIP).x == x) return;
  GUI::NGA::set(
    page, EVENTS::STRIP, GUI::NGA::Bounds{x, x, ::ORIGIN, ::ORIGIN});
  GUI::NGA::set(page, EVENTS::STRIP, GUI::NGA::Pan{x, ::ORIGIN});
}

void crossed(
  Vector<EVENTS::Mark> &found, const ARRANGEMENT::TRACK::LANE::Clip &span) {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (span.stock >= stocks.size()) return;
  for (const Event &one : stocks[span.stock].events)
    if (one.at >= span.from && one.at - span.from < span.frames)
      found.push_back(
        {span.stock, one.at, span.at + one.at - span.from,
         span.at + span.frames, one.kind, one.text});
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::EVENTS::gathered() -> Vector<Mark> {
  Vector<Mark> found;
  if (attended() == NONE || laned() == NONE) return found;
  for (const ARRANGEMENT::TRACK::LANE::Clip &span :
       TIMELINE::spans(attended(), laned()))
    ::crossed(found, span);
  std::ranges::sort(found, {}, &Mark::at);
  for (Whole n = 1; n < found.size(); ++n)
    found[n - 1].until = std::min(found[n - 1].until, found[n].at);
  return found;
}

void SOUND::VIEWS::SIGNALS::EVENTS::run(GUI::Handle page) {
  const Flag open = paged() == KIND::LOGIC;
  ::inset(page, open);
  hands(page, open);
  if (!open) return;
  ::viewed(page);
  compose(page);
}
