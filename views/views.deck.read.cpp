// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../text.hpp"
#include "../transport.hpp"
#include "views.deck.tempo.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot POSITION = "deck.position";
constexpr STRING::Hot SECONDS = "deck.position.seconds";
constexpr STRING::Hot FIGURE = "{:.3f}";

Flag timed = false;

auto spoken(Whole position) -> String {
  if (::timed)
    return TEXT::fill(
      ::SECONDS, std::format(::FIGURE, TRANSPORT::seconds(position)));
  const TRANSPORT::Place place = TRANSPORT::placed(TRANSPORT::pulsed(position));
  return std::format("{}.{}.{:03}", place.bar, place.beat, place.tick);
}

}  // namespace

auto SOUND::VIEWS::DECK::timed() -> Flag { return ::timed; }

void SOUND::VIEWS::DECK::read(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::POSITION)) ::timed = !::timed;
  GUI::set(page, ::POSITION, GUI::Text{::spoken(TRANSPORT::marker().position)});
}
