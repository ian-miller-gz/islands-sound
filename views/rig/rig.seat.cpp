// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.letters.hpp"
#include "rig.hpp"

namespace {
using namespace SOUND;
namespace RIG = SOUND::VIEWS::RIG;

constexpr Float SHARE = 0.5f;
constexpr Float RIM = 4.0f;
constexpr Float GAP = 2.0f;

auto id(const String &cell, STRING::Hot part) -> String {
  return cell + "." + part;
}

auto at(GUI::Handle page, STRING::Hot part) -> GUI::Position {
  return GUI::GET::position(page, ::id(RIG::PATTERN, part).c_str());
}

auto part(GUI::Handle page, STRING::Hot part) -> GUI::Extent {
  return GUI::GET::extent(page, ::id(RIG::PATTERN, part).c_str());
}

auto past(GUI::Handle page, const String &cell, STRING::Hot part, Float west)
  -> Float {
  GUI::set(
    page, ::id(cell, part).c_str(), GUI::Position{west, ::at(page, part).y});
  return west + ::part(page, part).w + RIG::AIR;
}

void east(GUI::Handle page, const String &cell, Float west, Float gap) {
  const Float restore = ::past(page, cell, RIG::ARMED, west);
  ::past(page, cell, RIG::RESTORED, restore);
  const Float set = ::past(page, cell, RIG::BOUND, restore + gap);
  ::past(page, cell, RIG::WARNED, ::past(page, cell, RIG::SET, set));
}

void value(
  GUI::Handle page, const String &cell, Float west, Float wide, Flag listed) {
  const GUI::Extent run = ::part(page, RIG::DIALLED);
  const GUI::Extent door = ::part(page, RIG::STEPPED);
  const Float knob = listed ? std::min(wide, run.h + ::RIM) : wide;
  const Float rest = std::max(wide - knob - ::GAP, 0.0f);
  const String dial = ::id(cell, RIG::DIALLED);
  const String steps = ::id(cell, RIG::STEPPED);
  GUI::set(page, dial.c_str(), GUI::Position{west, ::at(page, RIG::DIALLED).y});
  GUI::set(page, dial.c_str(), GUI::Extent{knob, run.h});
  GUI::set(
    page, steps.c_str(),
    GUI::Position{west + knob + ::GAP, ::at(page, RIG::STEPPED).y});
  GUI::set(page, steps.c_str(), GUI::Extent{listed ? rest : door.w, door.h});
}

}  // namespace

auto SOUND::VIEWS::RIG::column(
  GUI::Handle page, STRING::Hot list, const Vector<String> &names) -> Float {
  Whole widest = 0;
  for (const String &name : names)
    widest = std::max(widest, UNICODE::columns(name));
  const Float run =
    Float(widest) * LETTERS::ADVANCE * LETTER + ::at(page, NAMED).x + AIR;
  return std::min(run, ::SHARE * GUI::GET::measured(page, list).w);
}

void SOUND::VIEWS::RIG::seat(
  GUI::Handle page, const String &cell, const Seat &seat) {
  const GUI::Position name = ::at(page, NAMED);
  const Float west = seat.west + seat.column;
  const Float rest = std::max(seat.room - seat.column, 0.0f);
  const Float wide =
    seat.listed && seat.broad ? rest : std::min(rest, ::part(page, DIALLED).w);
  GUI::set(
    page, ::id(cell, NAMED).c_str(), GUI::Position{seat.west + name.x, name.y});
  GUI::set(
    page, ::id(cell, NAMED).c_str(),
    GUI::Extent{seat.column - name.x - AIR, ::part(page, NAMED).h});
  ::value(page, cell, west, wide, seat.listed);
  ::east(page, cell, west + wide + AIR, seat.gap);
}
