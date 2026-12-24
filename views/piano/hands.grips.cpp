// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.hands.hpp"
#include "piano.modes.hpp"
#include "piano.pips.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "grip";
constexpr STRING::Hot DRESS = "notegrip";
constexpr Float RAISED = 1.0f;

using VIEWS::ROLL::HANDS::Grip;

struct Worn {
  Flag seen = false;
  Grip grip;
};

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;
VIEWS::Sided<Vector<Worn>> worn;

VIEWS::Sided<VIEWS::ROLL::Seated> laid;
VIEWS::Sided<Flag> shown;

auto plate(Whole row) -> String {
  return GUI::SAC::SEAT::named(VIEWS::ROLL::board().c_str(), row);
}

void stand(GUI::Handle page, Whole row) {
  const String id = VIEWS::ROLL::HANDS::handle(row);
  BOARDS::place(page, ::plate(row).c_str(), "node", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::DRESS});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  GUI::set(page, id.c_str(), GUI::Visibility{false});
  ::worn().push_back({});
}

void wear(GUI::Handle page, Whole row, const Grip &now) {
  const String id = VIEWS::ROLL::HANDS::handle(row);
  Worn &worn = ::worn()[row];
  const Flag strayed = GUI::GET::position(page, id.c_str()).y != now.at.y;
  if (worn.seen && now == worn.grip && !strayed) return;
  GUI::set(page, id.c_str(), GUI::Visibility{true});
  GUI::set(page, id.c_str(), now.at);
  GUI::set(page, id.c_str(), GUI::Extent{now.wide, now.deep});
  worn = {true, now};
}

void hide(GUI::Handle page) {
  for (Whole row = 0; row < ::worn().size(); ++row) {
    if (!::worn()[row].seen) continue;
    const String id = VIEWS::ROLL::HANDS::handle(row);
    GUI::set(page, id.c_str(), GUI::Visibility{false});
    ::worn()[row].seen = false;
  }
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::handle(Whole row) -> String {
  return ::plate(row) + "." + ::STEM;
}

void SOUND::VIEWS::ROLL::HANDS::grip(
  GUI::Handle page, const Vector<Pip> &drawn) {
  if (VIEWS::reborn(::born())) ::stood() = 0;
  ::stood() = std::min<Whole>(::stood(), drawn.size());
  ::worn().resize(::stood());
  const Flag seen =
    ROLL::GET::notation() == TONAL && MODE::held() == MODE::SELECT;
  const Flag again =
    std::exchange(::shown(), seen) != seen || ::stood() != drawn.size();
  if (seen || !papered())
    for (; ::stood() < drawn.size(); ++::stood()) ::stand(page, ::stood());
  if (!seen) return ::hide(page);
  for (const Whole row : stirred(::laid(), drawn, again)) {
    if (row >= ::stood()) break;
    ::wear(page, row, resting(drawn[row]));
  }
}

void SOUND::VIEWS::ROLL::SHED::hands() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::stood() = 0;
  for (Whole row = 0; row < ::stood(); ++row)
    BOARDS::drop(page, HANDS::handle(row));
  ::stood() = 0;
}
