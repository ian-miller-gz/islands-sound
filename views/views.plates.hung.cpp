// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.internal.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;

struct Room {
  Float top = 0.0f, under = 0.0f, over = 0.0f, foot = 0.0f;
};

auto roomed(GUI::Handle page, STRING::Hot door, Float air) -> Room {
  const GUI::Position at = GUI::GET::origin(page, door);
  const Float held = GUI::GET::measured(page, door).h;
  const GUI::Position region = GUI::GET::origin(page, VIEWS::SPLIT::MAIN);
  const Float depth = GUI::GET::measured(page, VIEWS::SPLIT::MAIN).h;
  const Float foot = at.y + held + air;
  return {at.y, region.y + depth - foot, at.y - air - region.y, foot};
}

}  // namespace

auto SOUND::VIEWS::hung(
  GUI::Handle page, STRING::Hot door, Float tall, Float air) -> Hang {
  const ::Room room = ::roomed(page, door, air);
  if (tall <= room.under) return {room.foot, tall};
  if (tall <= room.over) return {room.top - air - tall, tall};
  if (room.under >= room.over) return {room.foot, std::max(room.under, 0.0f)};
  return {room.top - air - room.over, room.over};
}
