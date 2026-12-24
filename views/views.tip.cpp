// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLATE = "tip";
constexpr STRING::Hot ROOT = "root";
constexpr STRING::Hot LISTS[] = {"tracks.rows", "menu.rows"};
constexpr Float AIR = 10.0f;

auto rested(GUI::Handle page) -> String {
  const String hover(GUI::GET::hover(page));
  for (const STRING::Hot list : ::LISTS)
    if (hover.starts_with(String(list) + ".")) return list;
  return {};
}

}  // namespace

void SOUND::VIEWS::tipped() {
  const GUI::Handle page = document();
  if (!GUI::GET::visibility(page, ::PLATE)) return;
  const String list = ::rested(page);
  if (list.empty()) return;
  const GUI::Position corner = GUI::GET::origin(page, list.c_str());
  const GUI::Extent rows = GUI::GET::measured(page, list.c_str());
  const GUI::Extent tip = GUI::GET::extent(page, ::PLATE);
  const Float east = corner.x + rows.w + ::AIR;
  const Flag fits = east + tip.w <= GUI::GET::measured(page, ::ROOT).w;
  const Float west = corner.x - ::AIR - tip.w;
  if (!fits && west < 0.0f) return;
  GUI::set(
    page, ::PLATE,
    GUI::Position{fits ? east : west, GUI::GET::position(page, ::PLATE).y});
}
