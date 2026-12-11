// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "../../text.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot WHOSE = "signals.bend";

struct Offer {
  STRING::Hot label = "";
  Float bend = 0.0f;
};

constexpr Offer OFFERS[] = {{"menu.bend.straighten", 0.0f}};

Whole about = NONE;

auto worded(VIEWS::TOOLTIPS::Reading said) -> Vector<String> {
  Vector<String> rows;
  for (const ::Offer &offer : ::OFFERS) rows.push_back(said(offer.label));
  return rows;
}

auto asked(const GUI::NGA::Ask &ask) -> Whole {
  if (ask.board.empty() || ask.board != VIEWS::SIGNALS::board()) return NONE;
  if (!ask.target.empty()) return NONE;
  const Whole row =
    VIEWS::SIGNALS::handled(String(GUI::GET::hover(VIEWS::document())));
  return row < VIEWS::SIGNALS::shown().size() ? row : NONE;
}

void took() {
  const Whole taken = VIEWS::MENU::taken(::WHOSE);
  if (taken < std::size(::OFFERS))
    VIEWS::SIGNALS::bow(::about, ::OFFERS[taken].bend);
  if (taken != NONE || !VIEWS::MENU::standing()) ::about = NONE;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::BEND::menu(const GUI::NGA::Ask &ask) -> Flag {
  if (::about != NONE) ::took();
  const Whole row = ::asked(ask);
  if (row == NONE) return false;
  ::about = row;
  VIEWS::MENU::raise(::worded(TEXT::get), ask.x, ask.y, ::WHOSE);
  VIEWS::MENU::tips(::worded(VIEWS::TOOLTIPS::filled));
  return true;
}
