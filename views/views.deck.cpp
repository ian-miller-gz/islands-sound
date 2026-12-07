// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.internal.hpp"
#include "views.deck.restore.hpp"
#include "views.deck.tempo.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLAY = "deck.play";
constexpr STRING::Hot STOP = "deck.stop";
constexpr STRING::Hot BEHIND = "deck.behind";
constexpr STRING::Hot AHEAD = "deck.ahead";
constexpr STRING::Hot RECORD = "deck.record";
constexpr STRING::Hot LOOP = "deck.loop";
constexpr STRING::Hot CHASE = "deck.chase";

void marked(GUI::Handle page, STRING::Hot door, Flag engaged) {
  GUI::set(page, door, GUI::Style{engaged ? VIEWS::MARK : VIEWS::PLAIN});
}

constexpr STRING::Hot ARMED = "armed";

void reddened(GUI::Handle page, Flag armed) {
  GUI::set(page, ::RECORD, GUI::Style{armed ? ::ARMED : VIEWS::PLAIN});
}

void halted() {
  if (TRANSPORT::marker().playing) {
    TRANSPORT::stop();
    RENDER::settle();
    return;
  }
  TRANSPORT::locate(TRANSPORT::mark());
}

void shown(GUI::Handle page, const TRANSPORT::Marker &marker) {
  ::marked(page, ::PLAY, marker.playing);
  ::marked(page, ::LOOP, TRANSPORT::held().looping);
  ::marked(page, ::CHASE, VIEWS::chasing());
  ::reddened(page, CONTROL::reel().armed);
}

constexpr STRING::Hot TRACKS = "tracks";
constexpr STRING::Hot LENT = "told.lent";

void armed() {
  const Flag raise = !CONTROL::reel().armed;
  const Whole tracks = TIMELINE::held().tracks.size();
  if (raise && tracks > 0 && CONTROL::driven() >= tracks) {
    const Whole chosen = VIEWS::cursor(::TRACKS);
    CONTROL::drive(chosen < tracks ? chosen : 0);
  }
  CONTROL::arm(raise);
}

}  // namespace

void SOUND::VIEWS::DECK::play() {
  if (RENDER::VOICE::lent()) return TOLD::say(TEXT::get(::LENT));
  RENDER::spool();
  TRANSPORT::play(CONTROL::reel().armed);
}

void SOUND::VIEWS::DECK::halt() { ::halted(); }

void SOUND::VIEWS::DECK::toggle() {
  if (TRANSPORT::marker().playing) return ::halted();
  play();
}

void SOUND::VIEWS::DECK::home() { TRANSPORT::locate(0); }

void SOUND::VIEWS::DECK::arm() { ::armed(); }

void SOUND::VIEWS::DECK::loop() { cycled(); }

void SOUND::VIEWS::deck() {
  const GUI::Handle page = sheet();
  DECK::keys();
  if (GUI::GET::clicked(page, ::PLAY)) DECK::play();
  if (GUI::GET::clicked(page, ::STOP)) DECK::halt();
  if (GUI::GET::clicked(page, ::BEHIND)) TRANSPORT::behind();
  if (GUI::GET::clicked(page, ::AHEAD)) TRANSPORT::ahead();
  if (GUI::GET::clicked(page, ::RECORD)) DECK::arm();
  if (GUI::GET::clicked(page, ::LOOP)) DECK::loop();
  if (GUI::GET::clicked(page, ::CHASE)) VIEWS::chasing(!VIEWS::chasing());
  ::shown(page, TRANSPORT::marker());
  DECK::read(page);
  DECK::click(page);
  DECK::tempo(page);
  DECK::restore(page);
}
