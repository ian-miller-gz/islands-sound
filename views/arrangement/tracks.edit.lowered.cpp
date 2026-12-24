// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BODY = "tracks.body";
constexpr STRING::Hot FOOT = "tracks.edit.swatches";
constexpr Float PAD = 10.0f;

}  // namespace

void SOUND::VIEWS::TRACKS::raised(GUI::Handle page) {
  if (GUI::GET::visibility(page, SHEET)) return;
  GUI::set(page, SHEET, GUI::Visibility{true});
  VIEWS::room(
    GUI::GET::position(page, ::BODY).y + GUI::GET::position(page, ::FOOT).y +
      GUI::GET::extent(page, ::FOOT).h + ::PAD,
    0.0f);
}

void SOUND::VIEWS::TRACKS::lowered(GUI::Handle page) {
  if (GUI::GET::visibility(page, SHEET)) VIEWS::unroom();
  GUI::set(page, SHEET, GUI::Visibility{false});
  if (GUI::GET::editing(page) == FIELD) GUI::edit(page, "");
  if (VIEWS::MENU::standing()) VIEWS::MENU::lower();
  settled();
}
