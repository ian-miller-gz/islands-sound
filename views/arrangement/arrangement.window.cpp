// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/window.hpp>

#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "boxes.internal.hpp"
#include "ruler.internal.hpp"

namespace {

constexpr Float STILL = 0.0f;
constexpr Float BESIDE = 0.5f;
constexpr Whole AHEAD = 2;
const SOUND::CONSTANTS::Constant CLOSE{
  "arrangement.zoom.closest", "Closest arranger zoom", 4.0f, 1.0f, 32.0f};

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::axis() -> VIEWS::Axis {
  return {board(), GRAIN};
}

auto SOUND::VIEWS::ARRANGEMENT::scaled() -> Float {
  return AXIS::scaled(axis());
}

auto SOUND::VIEWS::ARRANGEMENT::seen() -> Span { return AXIS::seen(axis()); }

auto SOUND::VIEWS::ARRANGEMENT::sight() -> Sight {
  const GUI::Handle page = document();
  const String id = board();
  const GUI::Extent room = GUI::SAC::WINDOW::seen(
    GUI::GET::measured(page, id.c_str()),
    GUI::NGA::GET::zoom(page, id.c_str()));
  if (room.w <= ::STILL || room.h <= ::STILL) return {};
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(page, id.c_str());
  const Float across = room.w * ::BESIDE, down = room.h * ::BESIDE;
  return {
    false, pan.x - across, pan.x + room.w + across, pan.y - down,
    pan.y + room.h + down};
}

auto SOUND::VIEWS::ARRANGEMENT::within(const Sight &sight, const Box &box)
  -> Flag {
  if (sight.whole) return true;
  const Float west = across(box.at), north = rail(box.band);
  return west <= sight.east && west + across(box.frames) >= sight.west &&
         north <= sight.south && north + depth(box.band) >= sight.north;
}

auto SOUND::VIEWS::ARRANGEMENT::window() -> Float {
  return AXIS::window(axis());
}

auto SOUND::VIEWS::ARRANGEMENT::least() -> GUI::Extent {
  Whole reach = REACH;
  for (const Box &box : boxes())
    reach = std::max(reach, (box.at + box.frames) * ::AHEAD);
  const GUI::Extent seen = GUI::GET::measured(document(), board().c_str());
  const Float floor = GUI::SAC::WINDOW::least(seen.w, across(reach));
  return {floor, floor};
}

auto SOUND::VIEWS::ARRANGEMENT::most() -> GUI::Extent {
  const GUI::Extent seen = GUI::GET::measured(document(), board().c_str());
  const Float ceiling =
    std::max(GUI::SAC::WINDOW::least(seen.w, across(beat())), Float(::CLOSE));
  return {ceiling, ceiling};
}
