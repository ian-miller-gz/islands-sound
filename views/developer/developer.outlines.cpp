// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using DEVELOPER::Control;

constexpr STRING::Hot CHOSEN = "developer.chosen", OVER = "developer.over";
constexpr STRING::Hot TAG = "developer.tag", NAME = "developer.tag.name";
constexpr STRING::Hot PAGE = "developer.page";
constexpr STRING::Hot LINE = "{} {} {}";
constexpr Float SIZE = 12.0f, FRAME = 10.0f, AIR = 2.0f;

void framed(STRING::Hot frame, const Control &control, Flag wanted) {
  const GUI::Handle panel = DEVELOPER::panel();
  const GUI::Entry entry =
    GUI::GET::entry(DEVELOPER::page(control), control.id.c_str());
  const Flag shown =
    wanted && entry.shown && !DEVELOPER::PANEL::covered(control, entry);
  GUI::set(panel, frame, GUI::Visibility{shown});
  if (!shown) return;
  GUI::set(panel, frame, entry.origin);
  GUI::set(panel, frame, entry.measured);
}

void tagged(const Control &control) {
  const GUI::Handle panel = DEVELOPER::panel();
  const GUI::Entry entry =
    GUI::GET::entry(DEVELOPER::page(control), control.id.c_str());
  GUI::set(panel, TAG, GUI::Visibility{!control.id.empty()});
  if (control.id.empty()) return;
  const String line = std::format(::LINE, entry.id, entry.kind, entry.style);
  const Float wide =
    Float(line.size()) * VIEWS::LETTERS::ADVANCE * ::SIZE + ::FRAME;
  const Float tall = GUI::GET::extent(panel, ::TAG).h;
  const Float room = GUI::GET::measured(panel, ::PAGE).w - wide;
  const Float over = entry.origin.y - tall - ::AIR;
  const Float under = entry.origin.y + entry.measured.h + ::AIR;
  GUI::set(panel, ::NAME, GUI::Text{line});
  GUI::set(panel, ::TAG, GUI::Extent{wide, tall});
  GUI::set(
    panel, ::TAG,
    GUI::Position{
      std::clamp(entry.origin.x, 0.0f, std::max(room, 0.0f)),
      over < 0.0f ? under : over});
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::outlines() {
  const Control &over = PICK::over();
  ::framed(::CHOSEN, chosen(), !chosen().id.empty());
  ::framed(::OVER, over, !over.id.empty() && over != chosen());
  ::tagged(over);
}
