// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.hpp"
#include "views.raised.hpp"
#include "views.split.regions.hpp"

namespace {
using namespace SOUND;

constexpr Float UNSEEN = 0.0f;
constexpr STRING::Hot LISTS[] = {
  "menu",         "automate",      "params.choices", "lane.mapping",
  "lane.numbers", "graph.catalog", "choose"};

}  // namespace

auto SOUND::VIEWS::RAISED::listed(GUI::Handle page) -> Flag {
  if (page == GUI::NONE) return false;
  return std::ranges::any_of(::LISTS, [&](STRING::Hot list) {
    return GUI::GET::visibility(page, list) &&
           GUI::GET::measured(page, list).w > ::UNSEEN;
  });
}

auto SOUND::VIEWS::RAISED::listed() -> Flag {
  return listed(SPLIT::home()) || listed(SPLIT::second());
}
