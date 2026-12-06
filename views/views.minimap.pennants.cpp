// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "views.minimap.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLATE = "button";
constexpr STRING::Hot PENNANTS = "pennant";
constexpr Float FLY = 7.0f;
constexpr Float PENNANT = 6.0f;
constexpr Float ORIGIN = 0.0f;
constexpr Float RAISED = 1.0f;

auto pennant(const String &mark) -> String { return mark + "." + ::PENNANTS; }

}  // namespace

void SOUND::VIEWS::MINIMAP::fly(
  const String &mark, Flag west, STRING::Hot ink) {
  const GUI::Handle page = document();
  const String id = ::pennant(mark);
  GUI::NODES::create(page, mark.c_str(), ::PLATE, id.c_str());
  GUI::set(page, id.c_str(), GUI::Style{ink});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  flown(mark, west, ::ORIGIN, String());
}

void SOUND::VIEWS::MINIMAP::flown(
  const String &mark, Flag west, Float zoom, const String &name) {
  const GUI::Handle page = document();
  const String id = ::pennant(mark);
  const Float across = zoom > ::ORIGIN ? ::FLY / zoom : ::FLY;
  const Float pole = GUI::GET::extent(page, mark.c_str()).w;
  GUI::set(
    page, id.c_str(), GUI::Position{west ? pole - across : ::ORIGIN, ::ORIGIN});
  GUI::set(page, id.c_str(), GUI::Extent{across, ::PENNANT});
  GUI::TIP::note(page, id.c_str(), name);
}
