// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../control.hpp"
#include "params.bypass.hpp"
#include "params.group.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

auto id(const String &cell, STRING::Hot part) -> String {
  return cell + "." + part;
}

auto part(GUI::Handle page, STRING::Hot part) -> Float {
  const String id = ::id(VIEWS::RIG::PATTERN, part);
  return GUI::GET::extent(page, id.c_str()).w + VIEWS::RIG::AIR;
}

auto room(GUI::Handle page, const RACK::Row &row, Float wide) -> Float {
  const Flag held = CONTROL::SCRIPT::holding(RACK::addressed(row));
  const Flag engaged = held || RACK::listening(row) ||
                       CONTROL::MAP::bound(RACK::addressed(row)).number != NONE;
  return wide - ::part(page, VIEWS::RIG::ARMED) -
         (engaged ? ::part(page, RACK::BOUND) : 0.0f) -
         (held ? ::part(page, VIEWS::RIG::SET) : 0.0f);
}

auto door(GUI::Handle page, const RACK::Row &row) -> Float {
  if (!CONTROL::overridden(RACK::addressed(row))) return 0.0f;
  return ::part(page, VIEWS::RIG::RESTORED);
}

void head(GUI::Handle page, const String &cell, const RACK::Row &row) {
  for (STRING::Hot part :
       {RACK::STEPPED, RACK::MARKED, VIEWS::RIG::RESTORED, VIEWS::RIG::SET,
        VIEWS::RIG::WARNED, VIEWS::RIG::ARMED, RACK::BOUND})
    GUI::set(page, ::id(cell, part).c_str(), GUI::Visibility{false});
  GUI::set(
    page, ::id(cell, RACK::HEADED).c_str(), GUI::Text{RACK::headed(row)});
  RACK::bypass(page, cell, row);
  RACK::group(page, cell, row);
}

}  // namespace

void SOUND::VIEWS::RACK::seat(
  GUI::Handle page, const String &cell, const Row &row, const Lay &lay) {
  const Float door = ::door(page, row);
  RIG::seat(
    page, cell,
    {.column = lay.column,
     .room = ::room(page, row, lay.wide) - door,
     .gap = door,
     .west = lay.west,
     .listed = listed(row)});
}

void SOUND::VIEWS::RACK::show(
  GUI::Handle page, const String &cell, const Row &row, const Lay &lay) {
  const Flag top = head(row);
  GUI::set(page, ::id(cell, HEADED).c_str(), GUI::Visibility{top});
  for (STRING::Hot part : RIG::HINTS)
    GUI::set(page, ::id(cell, part).c_str(), GUI::Visibility{false});
  for (STRING::Hot part : {RIG::BYPASSED, HINTED, GROUPED})
    GUI::set(page, ::id(cell, part).c_str(), GUI::Visibility{false});
  for (STRING::Hot part : {NAMED, DIALLED})
    GUI::set(page, ::id(cell, part).c_str(), GUI::Visibility{!top});
  if (top) return ::head(page, cell, row);
  seat(page, cell, row, lay);
  title(page, cell, row, lay.column);
}
