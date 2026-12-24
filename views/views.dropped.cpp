// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.dropped.hpp"

#include <island/graphics/windows.hpp>
#include <island/input.drop.hpp>
#include <island/input.hpp>
#include <utility>

#include "../text.hpp"
#include "views.ask.hpp"
#include "views.attention.hpp"
#include "views.hpp"
#include "views.raised.hpp"
#include "views.refusals.hpp"
#include "views.windows.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ROOT = "root", COVERED = "refused.covered";

Vector<String> held;
Whole over = VIEWS::WINDOWS::HOME;

auto faced() -> GFX::Viewport {
  const Flag home = VIEWS::WINDOWS::current() == VIEWS::WINDOWS::HOME;
  return home ? GFX::WINDOWS::MAIN::viewport()
              : GFX::WINDOWS::GET::viewport(VIEWS::WINDOWS::number());
}

auto pointed() -> Whole {
  const VIEWS::WINDOWS::Stand stand(VIEWS::WINDOWS::AWAY);
  const Flag away = VIEWS::WINDOWS::standing() &&
                    INPUT::GET::pointer().window == VIEWS::WINDOWS::number();
  return away ? VIEWS::WINDOWS::AWAY : VIEWS::WINDOWS::HOME;
}

}  // namespace

void SOUND::VIEWS::DROPPED::frame() {
  ::held = INPUT::DROP::taken();
  ::over = ::pointed();
  if (::held.empty() || !RAISED::up()) return;
  ::held.clear();
  TOLD::say(TEXT::get(::COVERED));
}

auto SOUND::VIEWS::DROPPED::files() -> const Vector<String> & {
  static const Vector<String> none;
  return ::over == WINDOWS::current() ? ::held : none;
}

auto SOUND::VIEWS::DROPPED::at() -> GUI::Position {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const GFX::Viewport view = ::faced();
  const GUI::Extent sheet = GUI::GET::measured(document(), ::ROOT);
  if (view.w <= 0.0f || view.h <= 0.0f) return {};
  return {pointer.x / view.w * sheet.w, pointer.y / view.h * sheet.h};
}

auto SOUND::VIEWS::DROPPED::loose() -> Flag {
  return INPUT::DROP::GET::chord().alt;
}

void SOUND::VIEWS::DROPPED::land(const COMMANDS::Land &seat) {
  const COMMANDS::Answer told =
    COMMANDS::imported(std::exchange(::held, {}), seat);
  TOLD::say(told.done ? told.notice : REFUSALS::said(told.notice));
}

void SOUND::VIEWS::DROPPED::settle() {
  if (files().empty()) return;
  land({.track = ATTENTION::attended()});
}
