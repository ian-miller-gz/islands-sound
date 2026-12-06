// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <utility>

#include "../../commands.hpp"
#include "../../timeline.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MARK = "tracks.drop";
constexpr Float PITCH = 24.0f;
constexpr Float SLACK = 6.0f;
constexpr Float INSET = 8.0f;
constexpr STRING::Hot DOORS[] = {".edit", ".shed", ".mute", ".solo"};

struct Carry {
  Whole from = NONE;
  Float down = 0.0f;
  Flag moving = false;
};

Carry carry;

auto doored(GUI::Handle page) -> Flag {
  const String hover = String(GUI::GET::hover(page));
  for (const STRING::Hot door : ::DOORS)
    if (hover.ends_with(door)) return true;
  return false;
}

auto pressed(GUI::Handle page) -> Whole {
  if (::doored(page)) return NONE;
  const GUI::Position spot = GUI::GET::spot(page);
  const Whole first = GUI::GET::first(page, VIEWS::TRACKS::ROWS);
  for (Whole row = 0; first + row < TIMELINE::held().tracks.size(); ++row) {
    const String cell = std::format("{}.{}", VIEWS::TRACKS::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    const GUI::Position corner = GUI::GET::origin(page, cell.c_str());
    const GUI::Extent size = GUI::GET::measured(page, cell.c_str());
    if (
      spot.x >= corner.x && spot.x < corner.x + size.w && spot.y >= corner.y &&
      spot.y < corner.y + size.h)
      return first + row;
  }
  return NONE;
}

auto aimed(GUI::Handle page) -> Whole {
  const Float travel = GUI::GET::spot(page).y - ::carry.down;
  const Integer rows = Integer(TIMELINE::held().tracks.size());
  const Integer to = Integer(::carry.from) + std::lround(travel / ::PITCH);
  return Whole(std::clamp(to, Integer(0), rows - 1));
}

void marked(GUI::Handle page, Whole to) {
  const Flag shown = ::carry.moving && to != ::carry.from;
  GUI::set(page, ::MARK, GUI::Visibility{shown});
  if (!shown) return;
  const Whole first = GUI::GET::first(page, VIEWS::TRACKS::ROWS);
  const Whole seam = to > ::carry.from ? to + 1 : to;
  GUI::set(
    page, ::MARK,
    GUI::Position{
      ::INSET, ::INSET + (Float(seam) - Float(first)) * ::PITCH - 1.0f});
}

}  // namespace

void SOUND::VIEWS::TRACKS::ordering(GUI::Handle page) {
  if (GUI::GET::pressed(page))
    ::carry = {::pressed(page), GUI::GET::spot(page).y, false};
  if (::carry.from >= TIMELINE::held().tracks.size()) ::carry = {};
  if (::carry.from == NONE) return ::marked(page, NONE);
  if (std::abs(GUI::GET::spot(page).y - ::carry.down) > ::SLACK)
    ::carry.moving = true;
  const Whole to = ::aimed(page);
  ::marked(page, to);
  if (GUI::GET::held(page)) return;
  const Carry done = std::exchange(::carry, {});
  ::marked(page, NONE);
  if (!done.moving || to == done.from || !COMMANDS::ordered(done.from, to))
    return;
  GUI::set(page, ROWS, GUI::Cursor{to});
}

auto SOUND::VIEWS::TRACKS::ordering() -> String {
  if (::carry.from == NONE || !::carry.moving) return {};
  return std::format(" carrying {}", ::carry.from);
}
