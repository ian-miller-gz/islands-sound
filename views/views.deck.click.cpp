// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../transport.hpp"
#include "views.deck.tempo.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot CLICK = "deck.click";
constexpr STRING::Hot COUNT = "deck.count";
constexpr Whole BAR = 1;

}  // namespace

void SOUND::VIEWS::DECK::click(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::CLICK))
    TRANSPORT::CLICK::sound(!TRANSPORT::CLICK::sounding());
  if (GUI::GET::clicked(page, ::COUNT))
    TRANSPORT::CLICK::count(TRANSPORT::CLICK::counted() == 0 ? ::BAR : 0);
  GUI::set(
    page, ::CLICK,
    GUI::Style{TRANSPORT::CLICK::sounding() ? VIEWS::MARK : VIEWS::PLAIN});
  GUI::set(
    page, ::COUNT,
    GUI::Style{TRANSPORT::CLICK::counted() != 0 ? VIEWS::MARK : VIEWS::PLAIN});
}
