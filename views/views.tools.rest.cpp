// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "views.controls.hpp"
#include "views.internal.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

constexpr STRING::Hot MAIN = "main";
constexpr STRING::Hot MARK = "split.handle";
constexpr Float RULED = 74.0f;
constexpr Float WORSE = 10000.0f;

struct Face {
  STRING::Hot name = "";
  Float west = 0.0f, head = 0.0f;
};

constexpr Face FACES[] = {
  {"arrangement", 120.0f, ::RULED},
  {"piano", 52.0f, ::RULED},
  {"signals", 32.0f, ::RULED},
  {"wave", 0.0f, ::RULED},
  {"graph"}};

struct Zone {
  Float west = 0.0f, north = 0.0f, east = 0.0f, south = 0.0f;
};

auto faced(Whole region) -> const Face * {
  const Whole row = region == BELOW ? VIEWS::SPLIT::lower() : VIEWS::chosen();
  if (row == NONE) return nullptr;
  const VIEWS::SPLIT::Turn turn(region == BELOW);
  const String name = VIEWS::GET::face(VIEWS::registry()[row]).name;
  const auto at = std::ranges::find_if(
    ::FACES, [&](const Face &face) { return name == face.name; });
  return at == std::end(::FACES) ? nullptr : at;
}

void add(GUI::Handle page, Whole region, Vector<Zone> &zones) {
  const Face *face = ::faced(region);
  if (face == nullptr) return;
  const GUI::Position home = GUI::GET::origin(page, ::MAIN);
  const GUI::Extent main = GUI::GET::measured(page, ::MAIN);
  const Float top = home.y + (region == BELOW ? VIEWS::SPLIT::top() : 0.0f);
  zones.push_back(
    {home.x + face->west, top + face->head, home.x + main.w,
     top + VIEWS::SPLIT::depth(region)});
}

auto held(const Zone &zone, GUI::Extent plate, GUI::Position at)
  -> GUI::Position {
  return {
    std::max(std::min(at.x, zone.east - plate.w), zone.west),
    std::max(std::min(at.y, zone.south - plate.h), zone.north)};
}

auto cost(const Zone &zone, GUI::Extent plate, GUI::Position at) -> Float {
  const Float out = std::max(plate.w - (zone.east - zone.west), 0.0f) +
                    std::max(plate.h - (zone.south - zone.north), 0.0f);
  const GUI::Position to = ::held(zone, plate, at);
  return out * ::WORSE + std::hypot(to.x - at.x, to.y - at.y);
}

auto met(
  GUI::Position at, GUI::Extent plate, GUI::Position mark, GUI::Extent size)
  -> Flag {
  return at.x < mark.x + size.w && mark.x < at.x + plate.w &&
         at.y < mark.y + size.h && mark.y < at.y + plate.h;
}

auto parted(GUI::Handle page, GUI::Extent plate, GUI::Position at)
  -> GUI::Position {
  const GUI::Position mark = GUI::GET::origin(page, ::MARK);
  const GUI::Extent size = GUI::GET::measured(page, ::MARK);
  if (!::met(at, plate, mark, size)) return at;
  const Float edge = VIEWS::TOOLS::window(page).w - plate.w;
  return {std::min(mark.x + size.w, edge), at.y};
}

}  // namespace

auto SOUND::VIEWS::TOOLS::rest(GUI::Handle page, GUI::Position at)
  -> GUI::Position {
  Vector<Zone> zones;
  ::add(page, UPPER, zones);
  if (SPLIT::open()) ::add(page, BELOW, zones);
  if (zones.empty()) return at;
  const GUI::Extent plate = TOOLS::plate(page);
  const auto best = std::ranges::min_element(
    zones, {}, [&](const Zone &zone) { return ::cost(zone, plate, at); });
  return ::parted(page, plate, ::held(*best, plate, at));
}
