// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../../timeline.hpp"
#include "../views.controls.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;

constexpr STRING::Hot DOOR = "return";
constexpr Float ORIGIN = 0.0f;

struct Seen {
  const LANE::Face *face = nullptr;
  Float zoom = 0.0f;
  Whole clip = NONE;
};

VIEWS::Sided<Seen> seen;

auto door() -> String { return String(LANE::face().name) + "." + ::DOOR; }

auto rail(const GUI::NGA::Bounds &walls, Float zoom) -> Float {
  if (walls.west == GUI::Walls::NONE) return ::ORIGIN;
  return std::max(::ORIGIN, -walls.west * zoom);
}

auto floored(
  GUI::Handle page, const String &id, const LANE::Face &one, Float floor)
  -> Flag {
  const GUI::NGA::Zoom zoom = GUI::NGA::GET::zoom(page, id.c_str());
  const Flag entered =
    ::seen().face != &one || ::seen().clip != LANE::scoped(one);
  const Flag moved = !entered && zoom.value != ::seen().zoom;
  if (entered || (moved && zoom.value < floor)) {
    const VIEWS::View *face = LANE::faced();
    const Float down =
      VIEWS::GET::split(*face) || face->flat ? zoom.down : GUI::NGA::Zoom::SAME;
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Zoom{floor, down});
  }
  ::seen() = {
    &one, GUI::NGA::GET::zoom(page, id.c_str()).value, LANE::scoped(one)};
  return entered;
}

void walled(
  GUI::Handle page, const LANE::Face &one, const LANE::Clip &clip,
  const VIEWS::Overview &read) {
  const String id = LANE::field();
  const GUI::NGA::Bounds walls = GUI::NGA::GET::bounds(page, id.c_str());
  const Float rail = ::rail(walls, GUI::NGA::GET::zoom(page, id.c_str()).value);
  const Float opens = read.placed(clip.at);
  const Float closes = read.placed(clip.at + clip.frames);
  const Float wide = GUI::GET::measured(page, id.c_str()).w;
  const Flag entered =
    closes > opens && wide > rail &&
    ::floored(page, id, one, (wide - rail) / (closes - opens));
  const Float west = opens - rail / GUI::NGA::GET::zoom(page, id.c_str()).value;
  GUI::NGA::set(
    page, id.c_str(), GUI::NGA::Bounds{west, closes, walls.north, walls.south});
  if (entered)
    GUI::NGA::set(
      page, id.c_str(),
      GUI::NGA::Pan{west, GUI::NGA::GET::pan(page, id.c_str()).y});
  LANE::dim(clip, read, rail);
}

void rowed(
  GUI::Handle page, const LANE::Face &one, const LANE::Clip &clip,
  const VIEWS::Overview &read) {
  const Whole held = LANE::scoped(one);
  if (::seen().face != &one || ::seen().clip != held)
    read.scrolled(read.placed(clip.at));
  const String id = LANE::field();
  ::seen() = {&one, GUI::NGA::GET::zoom(page, id.c_str()).value, held};
  LANE::dim();
}

}  // namespace

void SOUND::VIEWS::LANE::bound() {
  const GUI::Handle page = document();
  const String door = ::door();
  const GUI::Handle tools = TOOLS::serves() ? TOOLS::page() : GUI::NONE;
  if (GUI::GET::clicked(tools, door.c_str())) scope(NONE);
  Face *one = held();
  if (one != nullptr && scoped(*one) != NONE && GET::scoped() == nullptr)
    scope(NONE);
  if (one != nullptr) returned(page, *one);
  ATTENTION::viewed().clip = one == nullptr ? NONE : scoped(*one);
  const Clip *clip = GET::scoped();
  dress(clip != nullptr);
  GUI::set(tools, door.c_str(), GUI::Visibility{clip != nullptr});
  const Overview read = clip == nullptr ? Overview{} : faced()->overview();
  if (clip == nullptr || read.placed == nullptr) {
    ::seen() = {};
    return dim();
  }
  if (read.scrolled != nullptr) return ::rowed(page, *one, *clip, read);
  ::walled(page, *one, *clip, read);
}
