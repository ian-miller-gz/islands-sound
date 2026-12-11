// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../views.letters.hpp"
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
constexpr Float STRIPED = (BOARD::CABLE - BOARD::LINE) / 2.0f;

VIEWS::Sided<Vector<String>> stood;
VIEWS::Sided<Whole> born;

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

void build(const Vector<BOARD::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = stands.size(); row < ::stood().size(); ++row)
    for (STRING::Hot name : {::ROUTED, ::WARNED})
      GUI::NODES::remove(page, ::part(::stood()[row], name).c_str());
  for (Whole row = ::stood().size(); row < stands.size(); ++row) {
    ::label(::part(stands[row].id, ::ROUTED), ::INK, {});
    ::label(::part(stands[row].id, ::WARNED), ::REFUSED, VIEWS::WARNING);
  }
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
    BOARD::rail(row) + (stand.laden ? BOARD::HEAD::ROUTE : ::STRIPED);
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
  if (VIEWS::reborn(::born())) ::stood().clear();
  if (stands.size() != ::stood().size()) ::build(stands);
  ::stood().clear();
  for (const Stand &stand : stands) ::stood().push_back(stand.id);
  for (Whole row = 0; row < stands.size(); ++row) ::laid(stands[row], row);
}
