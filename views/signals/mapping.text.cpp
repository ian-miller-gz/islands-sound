// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "name", WORDS = "words";
constexpr STRING::Hot PLAIN = "ink", GREY = "muted";
constexpr STRING::Hot BARE = "lane.mapping.rows.bare",
                      COUNTED = "lane.mapping.rows.counted";

auto spoken(const VIEWS::SIGNALS::Offer &offer) -> String {
  if (offer.words == NONE) return {};
  if (offer.words == 0) return TEXT::get(::BARE);
  return TEXT::fill(::COUNTED, offer.words);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::listing(STRING::Hot id, const Vector<Offer> &rows) {
  const GUI::Handle page = TOOLS::page();
  const Vector<Whole> shown = seats(id, rows.size());
  for (Whole seat = 0; seat < shown.size(); ++seat) {
    const String cell = std::format("{}.{}", id, seat);
    const Offer &offer = rows[shown[seat]];
    const String name = cell + "." + ::NAME;
    GUI::set(page, name.c_str(), GUI::Text{offer.name});
    GUI::set(
      page, name.c_str(), GUI::Style{offer.words == 0 ? ::GREY : ::PLAIN});
    GUI::set(page, (cell + "." + ::WORDS).c_str(), GUI::Text{::spoken(offer)});
  }
}
