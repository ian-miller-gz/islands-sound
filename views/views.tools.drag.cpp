// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <island/window/backend.hpp>

#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ROOT = "root";
constexpr Float SLACK = 1.5f;

struct Hold {
  GUI::Position lag;
  String set;
  Flag known = false;
};

VIEWS::WINDOWS::Each<Hold> holds;

auto strayed(GUI::Position lag, GUI::Position now) -> Flag {
  return std::abs(now.x - lag.x) > ::SLACK || std::abs(now.y - lag.y) > ::SLACK;
}

void bare(GUI::Handle page) {
  if (!WINDOW::GET::worn()) return;
  WINDOW::shape(WINDOW::ARROW);
  GUI::set(page, VIEWS::TOOLS::HANDLE, GUI::Visibility{true});
}

}  // namespace

auto SOUND::VIEWS::TOOLS::window(GUI::Handle page) -> GUI::Extent {
  return GUI::GET::measured(page, ::ROOT);
}

auto SOUND::VIEWS::TOOLS::plate(GUI::Handle page) -> GUI::Extent {
  const GUI::Extent bar = GUI::GET::extent(page, HANDLE);
  return {bar.w, bar.h + deep(page)};
}

auto SOUND::VIEWS::TOOLS::within(GUI::Handle page, GUI::Position at)
  -> GUI::Position {
  const GUI::Extent room = window(page);
  const GUI::Extent size = plate(page);
  return {
    std::clamp(at.x, std::min(size.w - room.w, 0.0f), 0.0f),
    std::clamp(at.y, 0.0f, std::max(room.h - size.h, 0.0f))};
}

void SOUND::VIEWS::TOOLS::drag(GUI::Handle page) {
  ::Hold &hold = ::holds();
  const GUI::Position spot = GUI::GET::spot(page);
  const GUI::Position at = GUI::GET::position(page, HANDLE);
  const GUI::Position kept = within(page, at);
  if (!hold.known) hold = {{spot.x - at.x, spot.y - at.y}, set(), true};
  if (kept != at) GUI::set(page, HANDLE, kept);
  const GUI::Position now = {spot.x - kept.x, spot.y - kept.y};
  if (::strayed(hold.lag, now) || hold.set != set()) ::bare(page);
}

void SOUND::VIEWS::TOOLS::dropped() { ::holds() = {}; }
