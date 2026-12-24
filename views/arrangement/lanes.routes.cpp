// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../views.routes.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot ROUTED = "route";
constexpr STRING::Hot WARNED = "warn";
constexpr STRING::Hot INK = "ink";
constexpr STRING::Hot REFUSED = "refused";
constexpr Float GAP = 2.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto part(const String &id, STRING::Hot name) -> String {
  return id + "." + name;
}

void label(const String &id, STRING::Hot style, const String &text) {
  const GUI::Handle page = VIEWS::document();
  BOARDS::place(page, BOARD::board().c_str(), "label", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{style});
  GUI::set(page, id.c_str(), GUI::Text{text});
  GUI::set(page, id.c_str(), GUI::Size{BOARD::FLOOR});
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, id.c_str(), GUI::Depth{BOARD::CREST});
}

void hung(const String &id) {
  ::label(::part(id, ::ROUTED), ::INK, {});
  ::label(::part(id, ::WARNED), ::REFUSED, VIEWS::WARNING);
}

void dropped(const String &id) {
  for (STRING::Hot name : {::ROUTED, ::WARNED})
    GUI::NODES::remove(VIEWS::document(), ::part(id, name).c_str());
}

void warned(const BOARD::Stand &stand, Flag open, Flag lost, Float north) {
  const GUI::Handle page = VIEWS::document();
  const String warn = ::part(stand.id, ::WARNED);
  const Flag shown = lost && (open || !stand.laden);
  const GUI::Extent extent =
    shown ? GUI::Extent{BOARD::FLOOR, BOARD::LINE} : GUI::Extent{};
  GUI::set(page, warn.c_str(), GUI::Position{BOARD::INSET, north});
  GUI::set(page, warn.c_str(), extent);
  GUI::set(page, warn.c_str(), GUI::Visibility{shown});
}

void laid(const BOARD::Stand &stand, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const VIEWS::Route route = VIEWS::routed(stand.track, stand.lane);
  const String said = ::part(stand.id, ::ROUTED);
  const Flag open = stand.laden && !BOARD::shut(stand.root, stand.fold);
  const Float north =
    BOARD::rail(row) + (stand.laden ? BOARD::HEAD::ROUTE : BOARD::level());
  const Float west = BOARD::INSET + (route.lost ? BOARD::FLOOR + ::GAP : 0.0f);
  ::warned(stand, open, route.lost, north);
  GUI::set(page, said.c_str(), GUI::Position{west, north});
  GUI::set(
    page, said.c_str(),
    open ? GUI::Extent{BOARD::HEAD::EAST - west, BOARD::LINE} : GUI::Extent{});
  GUI::set(page, said.c_str(), GUI::Visibility{open});
  if (open)
    VIEWS::LETTERS::fit(
      page, said.c_str(), VIEWS::said(route, page, said.c_str()));
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::routes(const Vector<Stand> &stands) {
  pooled(::pool(), stands.size(), {::hung, ::dropped});
  for (Whole row = 0; row < stands.size(); ++row) ::laid(stands[row], row);
}
