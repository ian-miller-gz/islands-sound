// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.modes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "grip";
constexpr STRING::Hot DRESS = "notegrip";
constexpr Float WIDE = 10.0f;
constexpr Float SHARE = 3.0f;
constexpr Float RAISED = 1.0f;
constexpr Float ORIGIN = 0.0f;

struct Worn {
  Flag seen = false;
  GUI::Position at;
  Float wide = 0.0f;
  auto operator==(const Worn &) const -> Bool = default;
};

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;
VIEWS::Sided<Vector<Worn>> worn;

auto plate(Whole row) -> String {
  return GUI::SAC::SEAT::named(VIEWS::ROLL::board().c_str(), row);
}

auto gripped(Whole length) -> Float {
  return std::min(::WIDE, VIEWS::ROLL::wide(length) / ::SHARE);
}

void stand(GUI::Handle page, Whole row) {
  const String id = VIEWS::ROLL::HANDS::handle(row);
  BOARDS::place(page, ::plate(row).c_str(), "node", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::DRESS});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  ::worn().push_back({});
}

void wear(GUI::Handle page, Whole row, const Worn &now) {
  const String id = VIEWS::ROLL::HANDS::handle(row);
  GUI::set(page, id.c_str(), GUI::Visibility{now.seen});
  GUI::set(page, id.c_str(), now.at);
  GUI::set(page, id.c_str(), GUI::Extent{now.wide, VIEWS::ROLL::TALL});
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::handle(Whole row) -> String {
  return ::plate(row) + "." + ::STEM;
}

auto SOUND::VIEWS::ROLL::HANDS::resting(const Pip &pip) -> GUI::Position {
  const Float grip = ::gripped(pip.length);
  const Vector<SYSTEMS::Piece> pieces =
    SYSTEMS::cut(pip.at, pip.at + pip.length);
  if (pieces.size() == 1) return {wide(pip.length) - grip, ::ORIGIN};
  const SYSTEMS::Place from = SYSTEMS::placed(pip.at);
  return {pieces.back().to - from.x - grip, pieces.back().top - from.y};
}

void SOUND::VIEWS::ROLL::HANDS::grip(
  GUI::Handle page, const Vector<Pip> &drawn) {
  if (VIEWS::reborn(::born())) ::stood() = 0;
  ::stood() = std::min<Whole>(::stood(), drawn.size());
  ::worn().resize(::stood());
  for (; ::stood() < drawn.size(); ++::stood()) ::stand(page, ::stood());
  const Flag seen = ROLL::GET::notation() == TONAL && !ROLL::drawn();
  for (Whole row = 0; row < drawn.size(); ++row) {
    const Worn now = {seen, resting(drawn[row]), ::gripped(drawn[row].length)};
    const String id = HANDS::handle(row);
    const Flag strayed = GUI::GET::position(page, id.c_str()).y != now.at.y;
    if (now == ::worn()[row] && !strayed) continue;
    ::wear(page, row, now);
    ::worn()[row] = now;
  }
}

auto SOUND::VIEWS::ROLL::HANDS::strayed(
  GUI::Handle page, Whole row, GUI::Position at) -> Flag {
  return drawn() && GUI::GET::position(page, ::plate(row).c_str()) != at;
}

void SOUND::VIEWS::ROLL::SHED::hands() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::stood() = 0;
  for (Whole row = 0; row < ::stood(); ++row)
    BOARDS::drop(page, HANDS::handle(row));
  ::stood() = 0;
}
