// SPDX-License-Identifier: AGPL-3.0-or-later
#include "lane.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot GROUND = "board";

struct Worn {
  String board;
  Flag scoped = false;
  auto operator==(const Worn &) const -> Bool = default;
};

VIEWS::Sided<Worn> worn;
VIEWS::Sided<Whole> born;

}  // namespace

void SOUND::VIEWS::LANE::dress(Flag scoped) {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::worn() = {};
  const ::Worn now = {scoped ? field() : String(), scoped};
  if (::worn() == now) return;
  if (::worn().scoped)
    GUI::set(page, ::worn().board.c_str(), GUI::Style{::GROUND});
  if (now.scoped) GUI::set(page, now.board.c_str(), GUI::Style{DRESS});
  ::worn() = now;
}
