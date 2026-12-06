// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.swatch.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEADED = "header";
constexpr STRING::Hot DRESSED = "dress";
constexpr STRING::Hot STRIPED = "stripe";
constexpr STRING::Hot MARK = "lanemark";
constexpr Float STRIPE = 4.0f;

VIEWS::Sided<Vector<String>> stood;
VIEWS::Sided<Whole> born;

auto header(const String &id) -> String { return id + "." + ::HEADED; }

auto part(const String &id, STRING::Hot name) -> String {
  return ::header(id) + "." + name;
}

auto style(
  const VIEWS::ARRANGEMENT::Stand &stand,
  const VIEWS::LANE::Mark &mark) -> STRING::Hot {
  const Flag marked = stand.track == mark.track && stand.lane == mark.lane;
  return marked ? ::MARK : stand.dress.c_str();
}

void heading(const String &id) {
  const GUI::Handle page = VIEWS::document();
  const String head = ::header(id);
  BOARDS::place(
    page, VIEWS::ARRANGEMENT::board().c_str(), "panel", head, {},
    {VIEWS::ARRANGEMENT::GUTTER, 0.0f});
  GUI::set(page, head.c_str(), GUI::Style{::HEADED});
  GUI::set(page, head.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::HEADER});
  GUI::NGA::set(page, head.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  BOARDS::place(page, head.c_str(), "panel", ::part(id, ::DRESSED), {}, {});
  const String stripe = ::part(id, ::STRIPED);
  BOARDS::place(page, head.c_str(), "panel", stripe, {}, {});
  GUI::set(page, stripe.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::RAISED});
}

void build(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = stands.size(); row < ::stood().size(); ++row)
    for (const String &part :
         {::header(::stood()[row]), VIEWS::ARRANGEMENT::cell(::stood()[row])})
      GUI::NODES::remove(page, part.c_str());
  for (Whole row = ::stood().size(); row < stands.size(); ++row) {
    ::heading(stands[row].id);
    VIEWS::ARRANGEMENT::naming(stands[row].id);
  }
}

void laid(
  const VIEWS::ARRANGEMENT::Stand &stand, Whole row,
  const VIEWS::LANE::Mark &mark) {
  namespace BOARD = SOUND::VIEWS::ARRANGEMENT;
  const GUI::Handle page = VIEWS::document();
  const String head = ::header(stand.id);
  const String worn = ::part(stand.id, ::DRESSED);
  const String stripe = ::part(stand.id, ::STRIPED);
  const Float deep = BOARD::depth(row);
  const Whole colour = TIMELINE::held().tracks[stand.track].colour;
  GUI::set(page, head.c_str(), GUI::Position{0.0f, BOARD::rail(row)});
  GUI::set(page, head.c_str(), GUI::Extent{BOARD::GUTTER, deep});
  GUI::set(page, worn.c_str(), GUI::Extent{BOARD::GUTTER, deep});
  GUI::set(page, worn.c_str(), GUI::Style{::style(stand, mark)});
  GUI::set(page, stripe.c_str(), GUI::Extent{::STRIPE, deep});
  GUI::set(page, stripe.c_str(), GUI::Style{VIEWS::stripe(colour).c_str()});
  BOARD::named(stand, row);
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::cells(const Vector<Stand> &stands) {
  if (VIEWS::reborn(::born())) ::stood().clear();
  if (stands.size() != ::stood().size()) ::build(stands);
  ::stood().clear();
  for (const Stand &stand : stands) ::stood().push_back(stand.id);
  const LANE::Mark mark = LANE::lit() ? LANE::marked() : LANE::Mark{};
  for (Whole row = 0; row < stands.size(); ++row)
    ::laid(stands[row], row, mark);
  routes(stands);
}
