// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../timeline.hpp"
#include "../views.swatch.hpp"
#include "arrangement.internal.hpp"
#include "lanes.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEADED = "header";
constexpr STRING::Hot DRESSED = "dress";
constexpr STRING::Hot STRIPED = "stripe";
constexpr Float STRIPE = 4.0f;

VIEWS::Sided<VIEWS::Pool> pool;

auto header(const String &id) -> String { return id + "." + ::HEADED; }

auto part(const String &id, STRING::Hot name) -> String {
  return ::header(id) + "." + name;
}

void hung(const String &id) {
  const GUI::Handle page = VIEWS::document();
  const String head = ::header(id);
  BOARDS::place(
    page, VIEWS::ARRANGEMENT::board().c_str(), "panel", head, {},
    {VIEWS::ARRANGEMENT::GUTTER, 0.0f});
  GUI::set(page, head.c_str(), GUI::Style{::HEADED});
  GUI::set(page, head.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::HEADER});
  GUI::NGA::set(page, head.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  BOARDS::place(
    page, head.c_str(), "panel", VIEWS::ARRANGEMENT::ground(id), {}, {});
  const String stripe = ::part(id, ::STRIPED);
  BOARDS::place(page, head.c_str(), "panel", stripe, {}, {});
  GUI::set(page, stripe.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::RAISED});
  VIEWS::ARRANGEMENT::naming(id);
}

void dropped(const String &id) {
  const GUI::Handle page = VIEWS::document();
  for (const String &part : {::header(id), VIEWS::ARRANGEMENT::cell(id)})
    GUI::NODES::remove(page, part.c_str());
}

void laid(const VIEWS::ARRANGEMENT::Stand &stand, Whole row) {
  namespace BOARD = SOUND::VIEWS::ARRANGEMENT;
  const GUI::Handle page = VIEWS::document();
  const String head = ::header(stand.id);
  const String worn = BOARD::ground(stand.id);
  const String stripe = ::part(stand.id, ::STRIPED);
  const Float deep = BOARD::depth(row);
  const Whole colour = TIMELINE::held().tracks[stand.track].colour;
  GUI::set(page, head.c_str(), GUI::Position{0.0f, BOARD::rail(row)});
  GUI::set(page, head.c_str(), GUI::Extent{BOARD::GUTTER, deep});
  GUI::set(page, worn.c_str(), GUI::Extent{BOARD::GUTTER, deep});
  GUI::set(page, stripe.c_str(), GUI::Extent{::STRIPE, deep});
  GUI::set(page, stripe.c_str(), GUI::Style{VIEWS::stripe(colour).c_str()});
  BOARD::named(stand, row);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::ground(const String &id) -> String {
  return ::part(id, ::DRESSED);
}

void SOUND::VIEWS::ARRANGEMENT::cells(const Vector<Stand> &stands) {
  pooled(::pool(), stands.size(), {::hung, ::dropped});
  for (Whole row = 0; row < stands.size(); ++row) ::laid(stands[row], row);
  dress(stands);
  routes(stands);
  parting();
}
