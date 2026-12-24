// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <common.hpp>

#include "../graph.hpp"
#include "../text.hpp"

#include "developer/developer.hpp"
#include "views.controls.hpp"
#include "views.internal.hpp"
#include "views.reborn.hpp"
#include "views.tooltips.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float UNMEASURED = 0.0f;

auto revived() -> Flag {
  VIEWS::SPLIT::Second &second = VIEWS::SPLIT::seconded();
  if (GUI::GET::generation(second.page) != 0) return false;
  second.page =
    GUI::load(VIEWS::SPLIT::named().c_str(), VIEWS::SPLIT::layout());
  if (TEXT::lay(second.page)) VIEWS::TOOLTIPS::lay(second.page);
  second.fresh = true;
  return true;
}

void keep() {
  VIEWS::SPLIT::Second &second = VIEWS::SPLIT::seconded();
  const VIEWS::View &unit = VIEWS::registry()[VIEWS::SPLIT::lower()];
  const String board = VIEWS::GET::board(unit);
  const GUI::Extent laid = GUI::GET::measured(second.page, board.c_str());
  if (second.fresh && laid.w <= ::UNMEASURED) return;
  if (std::exchange(second.fresh, false)) VIEWS::SPLIT::boarded(second.stood);
  VIEWS::SPLIT::board(second.stood);
}

}  // namespace

void SOUND::VIEWS::SPLIT::draw(GFX::Pass &pass) {
  if (seconded().page == GUI::NONE) return;
  const Flag again = ::revived();
  const GUI::Handle page = seconded().page;
  const Whole at = lower();
  GUI::place(page, at != NONE ? pass.viewport : GFX::Viewport{}, pass.window);
  if (at == NONE || registry()[at].run == nullptr) return;
  dress(page, roots());
  {
    const Turn turn(true);
    const Hearing hearing(BELOW);
    if (again) REBORN::laid(page);
    if (!RELAY::still(at)) registry()[at].run();
    REBORN::kept(page);
    ::keep();
  }
  TOOLTIPS::rows(page);
  DEVELOPER::flush(page, pass);
}
