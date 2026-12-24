// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include <island/graphics.hpp>
#include <island/gui/tip.hpp>

#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using DEVELOPER::Control;

constexpr STRING::Hot PLATE = "developer.tip", LINE = "developer.tip.line";
constexpr STRING::Hot PAGE = "developer.page", TAG = "developer.tag";
constexpr Float AIR = 2.0f, SIDES = 2.0f;

struct Folded {
  Whole lines = 1, widest = 0;
};

auto folded(const String &text, Whole columns) -> Folded {
  Folded fold;
  Whole held = 0;
  for (const auto &run : std::views::split(text, ' ')) {
    const Whole wide = UNICODE::columns(String(run.begin(), run.end()));
    const Flag over = held > 0 && held + 1 + wide > columns;
    fold.lines += over ? 1 : 0;
    held = over || held == 0 ? wide : held + 1 + wide;
    fold.widest = std::max(fold.widest, held);
  }
  return fold;
}

auto answer(const Control &control) -> String {
  const GUI::Handle page = DEVELOPER::page(control);
  const String noted = GUI::TIP::GET::note(page, control.id.c_str());
  if (!noted.empty()) return noted;
  return GUI::GET::text(page, (control.id + GUI::TIP::HINT).c_str());
}

auto sized(GUI::Handle panel, const String &text) -> GUI::Extent {
  const Float size = GUI::GET::size(panel, ::LINE);
  const Float scale = size / GFX::TEXT::EM;
  const GUI::Position rim = GUI::GET::position(panel, ::LINE);
  const Folded fold = ::folded(text, GUI::GET::wrap(panel, ::LINE));
  return {
    Float(fold.widest) * GFX::TEXT::GET::advance(scale) + ::SIDES * rim.x,
    size + Float(fold.lines - 1) * GFX::TEXT::GET::line(scale) +
      ::SIDES * rim.y};
}

auto placed(const GUI::Entry &entry, GUI::Extent box) -> GUI::Position {
  const GUI::Handle panel = DEVELOPER::panel();
  const GUI::Extent room = GUI::GET::measured(panel, ::PAGE);
  const Float free = GUI::GET::extent(panel, ::TAG).h + ::SIDES * ::AIR;
  const Float under = entry.origin.y + entry.measured.h + free;
  const Float over = entry.origin.y - free - box.h;
  return {
    std::clamp(entry.origin.x, 0.0f, std::max(room.w - box.w, 0.0f)),
    std::clamp(
      under + box.h > room.h ? over : under, 0.0f,
      std::max(room.h - box.h, 0.0f))};
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::tip() {
  const GUI::Handle panel = DEVELOPER::panel();
  const Control &control = PICK::over().id.empty() ? chosen() : PICK::over();
  const GUI::Entry entry =
    GUI::GET::entry(DEVELOPER::page(control), control.id.c_str());
  const String text = entry.shown ? ::answer(control) : String();
  const Flag shown = PICK::standing() && !text.empty();
  GUI::set(panel, ::PLATE, GUI::Visibility{shown});
  if (!shown) return;
  const GUI::Extent box = ::sized(panel, text);
  GUI::set(panel, ::LINE, GUI::Text{text});
  GUI::set(panel, ::PLATE, box);
  GUI::set(panel, ::PLATE, ::placed(entry, box));
}
