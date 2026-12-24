// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;
using COMMANDS::LEFT::Offer;

constexpr STRING::Hot ASK = "left.ask";
constexpr STRING::Hot NOTE = "left.note";
constexpr STRING::Hot TAKE = "left.take";
constexpr STRING::Hot DROP = "left.drop";
constexpr STRING::Hot FOUND = "left.note.found";
constexpr STRING::Hot NAMED = "left.note.named";

Flag hidden = false;

auto note(const Offer &offer) -> String {
  const String lasts =
    TRANSPORT::clocked(Whole(TRANSPORT::seconds(offer.frames)));
  if (offer.session.empty()) return TEXT::fill(::FOUND, lasts);
  return TEXT::fill(::NAMED, offer.session, lasts);
}

void taken() {
  COMMANDS::LEFT::answer(true);
  const String session = COMMANDS::LEFT::wanted();
  if (!session.empty()) VIEWS::FILE::ask(VIEWS::FILE::OPEN, session);
}

}  // namespace

auto SOUND::VIEWS::leaving() -> Flag {
  return !::hidden && COMMANDS::LEFT::offered() != nullptr;
}

void SOUND::VIEWS::left() {
  if (!FILE::asking() && !COMMANDS::LEFT::wanted().empty())
    COMMANDS::LEFT::waive();
  const GUI::Handle page = document();
  const Flag up = leaving();
  GUI::set(page, ::ASK, GUI::Visibility{up});
  if (!up) return;
  GUI::set(page, ::NOTE, GUI::Text{::note(*COMMANDS::LEFT::offered())});
  if (GUI::GET::clicked(page, ::TAKE)) return ::taken();
  if (GUI::GET::clicked(page, ::DROP)) return COMMANDS::LEFT::answer(false);
  if (escaped()) ::hidden = true;
}
