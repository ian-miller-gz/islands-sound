// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.bars.hpp"
#include "piano.easel.hpp"
#include "piano.grid.hpp"
#include "piano.keys.hpp"
#include "piano.loudness.hpp"
#include "piano.paper.hpp"
#include "piano.pips.hpp"
#include "piano.playhead.hpp"
#include "piano.rail.hpp"
#include "piano.seams.hpp"
#include "piano.staff.hpp"
#include "piano.stems.hpp"
#include "piano.tape.hpp"
#include "piano.touch.hpp"
#include "piano.washes.hpp"
#include "sheet/sheet.page.hpp"

void SOUND::VIEWS::ROLL::shed() {
  SHED::hands();
  SHED::heads();
  SHED::ghosts();
  SHED::pencil();
  SHED::repeats();
  SHED::plates();
  SHEET::SHED::page();
  SHED::keys();
  SHED::grid();
  SHED::head();
  SHED::shade();
  SHED::rail();
  SHED::plus();
  SHED::range();
  SHED::cycle();
  SHED::bars();
  VIEWS::CHANGES::shed(tape());
  SHED::ruler();
  SHED::seams();
  SHED::ends();
  SHED::loudness();
  STAFF::SHED::drawn();
  STAFF::SHED::stemmed();
}
