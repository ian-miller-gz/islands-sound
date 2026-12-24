// SPDX-License-Identifier: AGPL-3.0-or-later
#include <span>

#include "../../control.hpp"
#include "../views.letters.hpp"
#include "params.bypass.hpp"
#include "params.group.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot HEADS[] = {RACK::HEADED, RIG::BYPASSED, RACK::GROUPED};
constexpr STRING::Hot DIALS[] = {RACK::NAMED, RACK::DIALLED};
constexpr STRING::Hot SIDES[] = {RACK::STEPPED, RACK::MARKED, RIG::RESTORED,
                                 RIG::SET,      RIG::WARNED,  RIG::ARMED,
                                 RACK::BOUND};

auto id(const String &cell, STRING::Hot part) -> String {
  return cell + "." + part;
}

void show(
  GUI::Handle page, const String &cell, std::span<const STRING::Hot> parts,
  Flag on) {
  for (STRING::Hot part : parts)
    GUI::set(page, ::id(cell, part).c_str(), GUI::Visibility{on});
}

auto part(GUI::Handle page, STRING::Hot part) -> Float {
  const String id = ::id(RIG::PATTERN, part);
  return GUI::GET::extent(page, id.c_str()).w + RIG::AIR;
}

auto room(
  GUI::Handle page, const RACK::Row &row, const RACK::Standing &standing,
  Float wide) -> Float {
  const Flag held = CONTROL::SCRIPT::holding(row);
  const Flag engaged =
    held || RACK::listening(row) || standing.binding.number != NONE;
  return wide - ::part(page, RIG::ARMED) -
         (engaged ? ::part(page, RACK::BOUND) : 0.0f) -
         (held ? ::part(page, RIG::SET) : 0.0f);
}

auto cropped(GUI::Handle page, const String &whole, Float east) -> String {
  if (east <= 0.0f) return whole;
  const String name = ::id(RIG::PATTERN, RACK::HEADED);
  const Float west = GUI::GET::position(page, name.c_str()).x;
  return VIEWS::LETTERS::cropped(
    whole, east - west - RIG::AIR, GUI::GET::size(page, name.c_str()));
}

}  // namespace

void SOUND::VIEWS::RACK::crown(
  GUI::Handle page, const String &cell, const Row &row) {
  ::show(page, cell, ::DIALS, false);
  ::show(page, cell, ::SIDES, false);
  ::show(page, cell, RIG::HINTS, false);
  const String head = ::id(cell, HEADED);
  GUI::set(page, head.c_str(), GUI::Visibility{true});
  const Float door = bypass(page, cell, row);
  const Float west = group(page, cell, row);
  const String text = ::cropped(page, headed(row), west > 0.0f ? west : door);
  GUI::set(page, head.c_str(), GUI::Text{text});
}

void SOUND::VIEWS::RACK::show(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing, const Lay &lay) {
  ::show(page, cell, ::HEADS, false);
  ::show(page, cell, RIG::HINTS, false);
  ::show(page, cell, ::DIALS, true);
  const Float door =
    CONTROL::overridden(row) ? ::part(page, RIG::RESTORED) : 0.0f;
  RIG::seat(
    page, cell,
    {.column = lay.column,
     .room = ::room(page, row, standing, lay.wide) - door,
     .gap = door,
     .west = lay.west,
     .listed = RIG::listed(standing.published)});
  RIG::title(page, cell, titled(row));
}
