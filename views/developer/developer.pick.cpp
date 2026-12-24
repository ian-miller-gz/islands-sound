// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "developer.node.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace PICK = DEVELOPER::PICK;
using DEVELOPER::Control;

constexpr STRING::Hot COVER = "developer.cover";
constexpr Whole KEY = INPUT::KEYS::FUNCTION + 9;
constexpr Float STILL = 3.0f;

struct Press {
  GUI::Position from, carried;
  Control on;
  Flag again = false, standing = false, dragged = false;
};

Flag latched = false;
Control pointed;
Press press;

auto topmost(GUI::Position at) -> Control {
  const Vector<Control> found = PICK::stack(at);
  return found.empty() ? Control{} : found.front();
}

void pressed(GUI::Position at) {
  const Vector<Control> found = PICK::stack(at);
  const Control &chosen = DEVELOPER::chosen();
  const Flag here = std::ranges::find(found, chosen) != found.end();
  const Float moved = std::hypot(at.x - ::press.from.x, at.y - ::press.from.y);
  ::press = {
    .from = at,
    .on = here ? chosen : ::topmost(at),
    .again = here && (moved <= ::STILL || chosen == found.front()),
    .standing = true};
}

void dragged(GUI::Position at) {
  const GUI::Position by = {
    std::round(at.x - ::press.from.x), std::round(at.y - ::press.from.y)};
  if (!::press.dragged && std::hypot(by.x, by.y) <= ::STILL) return;
  ::press.dragged = true;
  DEVELOPER::choose(::press.on);
  if (DEVELOPER::chosen().id.empty()) return;
  DEVELOPER::NODE::shift(by.x - ::press.carried.x, by.y - ::press.carried.y);
  ::press.carried = by;
}

void released() {
  if (::press.dragged) return;
  if (!::press.again) return DEVELOPER::choose(::topmost(::press.from));
  PICK::beneath();
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::PICK::standing() -> Flag {
  return DEVELOPER::standing() && (::latched || INPUT::GET::held(::KEY));
}

void SOUND::VIEWS::DEVELOPER::PICK::latch(Flag on) { ::latched = on; }

auto SOUND::VIEWS::DEVELOPER::PICK::latched() -> Flag { return ::latched; }

auto SOUND::VIEWS::DEVELOPER::PICK::over() -> const Control & {
  return ::pointed;
}

void SOUND::VIEWS::DEVELOPER::PICK::beneath() {
  const Vector<Control> found = stack(::press.from);
  const auto at = std::ranges::find(found, chosen());
  if (at == found.end()) return;
  choose(at + 1 == found.end() ? found.front() : *(at + 1));
}

void SOUND::VIEWS::DEVELOPER::PICK::frame() {
  const GUI::Handle panel = DEVELOPER::panel();
  GUI::set(panel, ::COVER, GUI::Visibility{standing()});
  const Flag aimed = String(GUI::GET::hover(panel)) == ::COVER;
  const GUI::Position at = GUI::GET::spot(panel);
  const Flag fell = aimed && standing() && GUI::GET::pressed(panel);
  const Flag held = GUI::GET::held(panel);
  const Flag clicked = GUI::GET::clicked(panel, ::COVER);
  ::pointed = aimed && standing() && !held ? ::topmost(at) : Control{};
  if (fell) ::pressed(at);
  if (!::press.standing) return;
  if (held && !clicked) return ::dragged(at);
  ::press.standing = false;
  ::released();
}
