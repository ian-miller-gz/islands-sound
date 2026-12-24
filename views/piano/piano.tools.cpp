// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../boards.hpp"
#include "piano.acts.hpp"
#include "piano.bars.hpp"
#include "piano.bench.hpp"
#include "piano.doors.hpp"
#include "piano.easel.hpp"
#include "piano.grid.hpp"
#include "piano.keys.hpp"
#include "piano.loudness.hpp"
#include "piano.notation.hpp"
#include "piano.park.hpp"
#include "piano.playhead.hpp"
#include "piano.rail.hpp"
#include "piano.seams.hpp"
#include "piano.staff.hpp"
#include "piano.rows.hpp"
#include "piano.tape.hpp"
#include "piano.touch.hpp"
#include "piano.washes.hpp"
#include "sheet/sheet.page.hpp"

namespace {
using namespace SOUND;

using Acts = void (*[])();

void rails() {
  VIEWS::ROLL::rail();
  VIEWS::ROLL::plus();
}

void bared() {
  VIEWS::ROLL::SHED::rail();
  VIEWS::ROLL::SHED::plus();
}

void grounds() {
  VIEWS::ROLL::keys();
  VIEWS::ROLL::grid();
}

void clear() {
  VIEWS::ROLL::SHED::keys();
  VIEWS::ROLL::SHED::grid();
}

constexpr Acts RAILS = {::rails, ::bared}, GROUNDS = {::grounds, ::clear};

}  // namespace

void SOUND::VIEWS::ROLL::tools() {
  ROWS::rows();
  rest();
  STAFF::drawn();
  ruler();
  dials();
  doors();
  changes();
  bars();
  hands();
  keyed();
  ::RAILS[papered()]();
  easel();
  mirrors(document());
  ::GROUNDS[papered()]();
  range();
  seams();
  ends();
  head();
  SHEET::pointed();
  shade();
  LOUDNESS::watch(document());
  VIEWS::pointed(document(), board(), MODE::held() == MODE::SELECT);
}
