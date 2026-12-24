// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.loose.hpp"
#include "piano.loudness.hpp"
#include "piano.notation.hpp"
#include "piano.overview.hpp"
#include "piano.paper.hpp"
#include "piano.park.hpp"
#include "piano.playhead.hpp"
#include "piano.stems.hpp"
#include "piano.touch.hpp"
#include "sheet/sheet.page.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "piano";

VIEWS::Sided<Vector<VIEWS::ROLL::Pip>> shown;
VIEWS::Sided<Flag> parked;
VIEWS::Sided<Whole> born;

void plates(GUI::Handle page) {
  VIEWS::ROLL::SYSTEMS::laid();
  Vector<VIEWS::ROLL::Pip> wanted = VIEWS::ROLL::pips();
  VIEWS::ROLL::loosed(wanted);
  const String board = VIEWS::ROLL::board();
  const Vector<Flag> kept = VIEWS::ROLL::HANDS::kept(page, ::shown(), wanted);
  BOARDS::sweep(page, board.c_str(), wanted.size(), ::shown().size());
  for (Whole row = ::shown().size(); row < wanted.size(); ++row)
    BOARDS::place(
      page, board.c_str(), "node", GUI::SAC::SEAT::named(board.c_str(), row),
      {}, {});
  const Vector<VIEWS::ROLL::Pip> was = std::move(::shown());
  ::shown() = wanted;
  VIEWS::ROLL::steadied(page, wanted, kept);
  VIEWS::ROLL::turned(was != wanted);
  if (VIEWS::ROLL::papered())
    VIEWS::ROLL::STAFF::SHED::stemmed();
  else
    VIEWS::ROLL::STAFF::stemmed();
  VIEWS::ROLL::seat(page, wanted, was);
  VIEWS::ROLL::SHEET::paged();
}

void run() {
  const GUI::Handle page = VIEWS::document();
  VIEWS::ROLL::pin(true);
  VIEWS::ROLL::SYSTEMS::laid();
  if (VIEWS::reborn(::born())) {
    if (VIEWS::regrown()) VIEWS::ROLL::follow(VIEWS::ROLL::chosen(::shown()));
    ::shown().clear();
    ::parked() = VIEWS::LANE::GET::seen();
  }
  VIEWS::ROLL::bound();
  VIEWS::ROLL::chase();
  VIEWS::ROLL::settle();
  if (!::parked()) {
    VIEWS::ROLL::park();
    ::parked() = true;
  }
  VIEWS::ROLL::scripted(false);
  VIEWS::ROLL::tools();
  ::plates(page);
  VIEWS::ROLL::loudness();
  VIEWS::ROLL::walk(page);
  VIEWS::ROLL::pin(false);
}

}  // namespace

auto SOUND::VIEWS::ROLL::face() -> const VIEWS::View& {
  static const View unit = {
    .name = ::NAME,
    .split = split,
    .least = least,
    .most = most,
    .controls = {ZOOM, PAN},
    .run = ::run,
    .state = state,
    .overview = overview,
    .shed = shed,
    .spread = spread,
    .aimed = SYSTEMS::aimed};
  return unit;
}

void SOUND::VIEWS::ROLL::SHED::plates() {
  const GUI::Handle page = VIEWS::document();
  if (VIEWS::reborn(::born())) ::shown().clear();
  BOARDS::sweep(page, board().c_str(), 0, ::shown().size());
  ::shown().clear();
}

auto SOUND::VIEWS::ROLL::board() -> String {
  return String(::NAME) + "." + BOARD;
}

auto SOUND::VIEWS::ROLL::plates() -> const Vector<Pip>& { return ::shown(); }
