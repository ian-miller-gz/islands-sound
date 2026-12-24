// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/nga.hpp>

#include "../views.tools.internal.hpp"
#include "piano.internal.hpp"
#include "piano.paper.hpp"
#include "piano.park.hpp"
#include "piano.rail.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace TOOLS = SOUND::VIEWS::TOOLS;

constexpr Float ORIGIN = 0.0f;

VIEWS::Sided<Float> kept = {{ROLL::RAILED, ROLL::RAILED}};
VIEWS::Sided<Float> depths;

auto panelled(GUI::Extent seen) -> ROLL::Sight {
  const GUI::Handle page = TOOLS::page();
  const GUI::Extent plate = TOOLS::plate(page);
  const GUI::Position stand = TOOLS::GET::stand();
  const Float west = TOOLS::window(page).w - plate.w + stand.x;
  const String id = ROLL::board();
  const GUI::Position home = GUI::GET::origin(VIEWS::document(), id.c_str());
  const Float wide = GUI::GET::measured(VIEWS::document(), id.c_str()).w;
  const Float head = (stand.y - home.y) / ROLL::scaled();
  const Float foot = head + plate.h / ROLL::scaled();
  const Flag beside = west >= home.x + wide || west + plate.w <= home.x;
  if (beside || foot <= ::ORIGIN || head >= seen.h) return {};
  return {std::max(head, ::ORIGIN), std::min(foot, seen.h)};
}

auto walled(GUI::NGA::Bounds walls) -> GUI::NGA::Bounds {
  const Float seen = ROLL::window().h;
  const ROLL::Sight sight = ROLL::sight();
  if (sight.from > ::ORIGIN)
    return {walls.west, walls.east, -sight.from, std::max(walls.south, seen)};
  if (walls.south > sight.to) walls.south += seen - sight.to;
  return walls;
}

auto lasting(GUI::NGA::Bounds now) -> GUI::NGA::Bounds {
  const Float deep = ROLL::SYSTEMS::GET::deep();
  const Flag shorter = deep < std::exchange(::depths(), deep);
  const String id = ROLL::board();
  const GUI::NGA::Bounds was =
    GUI::NGA::GET::bounds(VIEWS::document(), id.c_str());
  if (shorter || was.east != was.west) return now;
  const Float down = GUI::NGA::GET::pan(VIEWS::document(), id.c_str()).y;
  const Float foot = down + ROLL::window().h;
  now.north = std::min(now.north, std::max(was.north, down));
  now.south = std::max(now.south, std::min(was.south, foot));
  return now;
}

}  // namespace

auto SOUND::VIEWS::ROLL::sight() -> Sight {
  const GUI::Extent seen = window();
  const Sight whole = {::ORIGIN, seen.h};
  const Flag shown = GUI::GET::visibility(TOOLS::page(), TOOLS::HANDLE);
  const Flag floats = shown && !TOOLS::GET::docked();
  if (!papered() || !floats) return whole;
  const Sight panel = ::panelled(seen);
  if (panel.to == ::ORIGIN) return whole;
  if (panel.from >= seen.h - panel.to) return {::ORIGIN, panel.from};
  return {panel.to, seen.h};
}

void SOUND::VIEWS::ROLL::bound() {
  const GUI::Handle page = document();
  const String id = board();
  const Float walled = GUI::NGA::GET::bounds(page, id.c_str()).west;
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(page, id.c_str());
  const Float west = -margin() / scaled();
  const Float east = papered() ? west : GUI::NGA::Bounds::NONE;
  const GUI::NGA::Bounds walls = {west, east, ::ORIGIN, SYSTEMS::GET::deep()};
  GUI::NGA::set(
    page, id.c_str(), papered() ? ::lasting(::walled(walls)) : walls);
  if (margin() > ::kept() && pan.x == walled)
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pan{west, pan.y});
  ::kept() = margin();
}
