// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../transport.hpp"
#include "views.deck.tempo.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot POSITION = "deck.position";

Flag timed = false;

auto spoken(Whole position) -> String {
  if (::timed)
    return std::format("{:.3f} s", TRANSPORT::seconds(position));
  const TRANSPORT::Place place =
    TRANSPORT::placed(TRANSPORT::pulsed(position));
  return std::format("{}.{}.{:03}", place.bar, place.beat, place.tick);
}

}  // namespace

void SOUND::VIEWS::DECK::read(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::POSITION)) ::timed = !::timed;
  GUI::set(
    page, ::POSITION,
    GUI::Text{::spoken(TRANSPORT::marker().position)});
}
