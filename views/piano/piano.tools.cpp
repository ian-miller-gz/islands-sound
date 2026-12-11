// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../boards.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.loudness.hpp"
#include "piano.notation.hpp"
#include "piano.paper.hpp"
#include "piano.staff.hpp"

void SOUND::VIEWS::ROLL::tools() {
  VIEWS::ROLL::ROWS::rows();
  VIEWS::ROLL::rest();
  VIEWS::ROLL::STAFF::drawn();
  VIEWS::ROLL::ruler();
  VIEWS::ROLL::dials();
  VIEWS::ROLL::doors();
  VIEWS::ROLL::hands();
  VIEWS::ROLL::keyed();
  VIEWS::ROLL::rail();
  VIEWS::ROLL::plus();
  VIEWS::ROLL::easel();
  VIEWS::ROLL::mirrors(VIEWS::document());
  VIEWS::ROLL::keys();
  VIEWS::ROLL::grid();
  VIEWS::ROLL::range();
  VIEWS::ROLL::STAFF::clef();
  VIEWS::ROLL::seams();
  VIEWS::ROLL::ends();
  VIEWS::ROLL::head();
  VIEWS::ROLL::LOUDNESS::watch(VIEWS::document());
  VIEWS::pointed(
    VIEWS::document(), VIEWS::ROLL::board(), !VIEWS::ROLL::drawn());
}
