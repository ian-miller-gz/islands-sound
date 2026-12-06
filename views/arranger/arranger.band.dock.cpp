// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../arrangement/arrangement.face.hpp"
#include "../views.split.regions.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLATE = "arranger.palette";
constexpr STRING::Hot RULE = "arranger.rule";
constexpr Float WIDE = 106.0f;
constexpr Float DEEP = 22.0f;
constexpr Float AIR = 6.0f;
constexpr Float ORIGIN = 0.0f;
constexpr Float NEAR = 0.5f;

struct Door {
  STRING::Hot id;
  GUI::Position docked;
};

constexpr Door DOORS[] = {
  {"arranger.session", {8.0f, 0.0f}},
  {"arrangement.snap", {40.0f, 0.0f}},
  {"arrangement.select", {72.0f, 0.0f}}};

struct Cut {
  GUI::Extent grip, plate;
  GUI::Position at;
  GUI::Position doors[std::size(DOORS)];
  GUI::Extent sizes[std::size(DOORS)];
  Flag seen = false;
};

Cut whole;

auto authored(GUI::Handle page) -> const Cut & {
  if (::whole.seen) return ::whole;
  ::whole = {
    .grip = GUI::GET::extent(page, VIEWS::ARRANGER::TOOLS::HANDLE),
    .plate = GUI::GET::extent(page, ::PLATE),
    .at = GUI::GET::position(page, VIEWS::ARRANGER::TOOLS::HANDLE),
    .seen = true};
  for (Whole door = 0; door < std::size(::DOORS); ++door) {
    ::whole.doors[door] = GUI::GET::position(page, ::DOORS[door].id);
    ::whole.sizes[door] = GUI::GET::extent(page, ::DOORS[door].id);
  }
  return ::whole;
}

void sized(GUI::Handle page, STRING::Hot id, GUI::Extent wanted) {
  const GUI::Extent held = GUI::GET::extent(page, id);
  if (held.w != wanted.w || held.h != wanted.h) GUI::set(page, id, wanted);
}

void stood(GUI::Handle page, STRING::Hot id, GUI::Position wanted) {
  const GUI::Position held = GUI::GET::position(page, id);
  if (held.x != wanted.x || held.y != wanted.y) GUI::set(page, id, wanted);
}

}  // namespace

auto SOUND::VIEWS::ARRANGER::TOOLS::seated(Whole region, Flag session)
  -> Whole {
  return region + (session ? std::size(SPLIT::REGIONS) : 0);
}

auto SOUND::VIEWS::ARRANGER::TOOLS::docked(GUI::Handle page)
  -> GUI::Position {
  return {::authored(page).at.x, ::ORIGIN - SPLIT::inset(page)};
}

void SOUND::VIEWS::ARRANGER::TOOLS::fit(GUI::Handle page, Flag session) {
  const ::Cut &cut = ::authored(page);
  ::sized(page, HANDLE, session ? GUI::Extent{::WIDE, cut.grip.h} : cut.grip);
  ::sized(page, ::PLATE, session ? GUI::Extent{::WIDE, ::DEEP} : cut.plate);
  GUI::set(page, ::RULE, GUI::Visibility{!session});
  for (Whole door = 0; door < std::size(::DOORS); ++door) {
    const GUI::Extent size = cut.sizes[door];
    ::stood(
      page, ::DOORS[door].id,
      session ? ::DOORS[door].docked : cut.doors[door]);
    ::sized(
      page, ::DOORS[door].id, session ? GUI::Extent{size.w, ::DEEP} : size);
  }
}

void SOUND::VIEWS::ARRANGER::TOOLS::beside(
  GUI::Handle page, Flag session, GUI::Position stands) {
  const GUI::Position dock = docked(page);
  const Flag home = session && std::abs(stands.x - dock.x) < ::NEAR &&
                    std::abs(stands.y - dock.y) < ::NEAR;
  ARRANGEMENT::spare(page, home ? ::WIDE - dock.x + ::AIR : ::ORIGIN);
}
