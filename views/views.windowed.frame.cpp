// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/graphics/windows.hpp>

#include "views.attention.hpp"
#include "views.automate.hpp"
#include "views.choose.hpp"
#include "views.controls.hpp"
#include "views.draw.hpp"
#include "views.frame.hpp"
#include "views.internal.hpp"
#include "views.kept.hpp"
#include "views.menu.acts.hpp"
#include "views.reborn.hpp"
#include "views.split.hpp"
#include "views.tools.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float UNMEASURED = 0.0f;

Flag loaded = false;
FIELDS::Map boards;

void keep() {
  const VIEWS::View &unit = VIEWS::registry()[VIEWS::chosen()];
  const String board = VIEWS::GET::board(unit);
  const GUI::Extent laid = GUI::GET::measured(VIEWS::sheet(), board.c_str());
  if (::loaded && laid.w <= ::UNMEASURED) return;
  if (std::exchange(::loaded, false)) VIEWS::KEPT::boarded(::boards, unit);
  VIEWS::KEPT::board(::boards, unit);
}

void run() {
  const Whole row = VIEWS::chosen();
  const VIEWS::View &unit = VIEWS::registry()[row];
  if (unit.run != nullptr && !VIEWS::SPLIT::RELAY::still(row)) {
    const VIEWS::Hearing hearing(VIEWS::SPLIT::UPPER);
    VIEWS::ATTENTION::run(row);
  }
  VIEWS::WINDOWS::settle();
  ::keep();
}

}  // namespace

auto SOUND::VIEWS::WINDOWS::fresh() -> Flag & { return ::loaded; }

auto SOUND::VIEWS::WINDOWS::stood() -> FIELDS::Map & { return ::boards; }

void SOUND::VIEWS::WINDOWS::frame(Vector<GFX::Pass> &passes) {
  if (!tended()) return;
  const Stand stand(AWAY);
  const Regional regional;
  const Flag again = revived();
  const GFX::Viewport viewport = GFX::WINDOWS::GET::viewport(number());
  GUI::place(sheet(), viewport, number());
  if (again) REBORN::laid(sheet());
  dress(sheet());
  chose();
  SPLIT::frame();
  wheeled();
  MENU::frame();
  CHOOSE::frame();
  MENU::keys();
  AUTOMATE::picking();
  VIEWS::doors();
  ::run();
  REBORN::kept(sheet());
  show();
  TOOLS::settle();
  passes.push_back(drawn(viewport));
}
