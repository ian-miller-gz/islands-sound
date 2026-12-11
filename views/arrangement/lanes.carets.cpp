// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "../../text.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot FOLDED = "fold";
constexpr STRING::Hot SHUT = "+";
constexpr STRING::Hot OPENED = "-";
constexpr STRING::Hot FOLDS = "lane.fold", ARMS = "lane.arm";

VIEWS::Sided<Vector<String>> stood;
VIEWS::Sided<Whole> born;

void door(const String &id) {
  const GUI::Handle page = VIEWS::document();
  for (const String &part : {BOARD::caret(id), BOARD::armer(id)}) {
    const Float side = part == BOARD::armer(id) ? BOARD::ARM : BOARD::SIDE;
    BOARDS::place(
      page, BOARD::board().c_str(), "button", part, {}, {side, side});
    GUI::NGA::set(
      page, part.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
    GUI::set(page, part.c_str(), GUI::Depth{BOARD::CREST});
  }
  GUI::set(page, BOARD::caret(id).c_str(), GUI::Size{BOARD::FLOOR});
  GUI::TIP::note(
    page, BOARD::caret(id).c_str(),
    TEXT::get(String(::FOLDS) + GUI::TIP::HINT));
  GUI::TIP::note(
    page, BOARD::armer(id).c_str(), TEXT::get(String(::ARMS) + GUI::TIP::HINT));
}

void build(const Vector<BOARD::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = stands.size(); row < ::stood().size(); ++row)
    for (const String &part :
         {BOARD::caret(::stood()[row]), BOARD::armer(::stood()[row])})
      GUI::NODES::remove(page, part.c_str());
  for (Whole row = ::stood().size(); row < stands.size(); ++row)
    ::door(stands[row].id);
}

void laid(const BOARD::Stand &stand, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const String id = BOARD::caret(stand.id);
  const Float side = stand.laden ? BOARD::SIDE : 0.0f;
  GUI::set(
    page, id.c_str(),
    GUI::Position{
      BOARD::HEAD::FOLD,
      BOARD::rail(row) + BOARD::HEAD::DOORS + BOARD::HEAD::CENTRED});
  GUI::set(page, id.c_str(), GUI::Extent{side, side});
  GUI::set(page, id.c_str(), GUI::Visibility{stand.laden});
  GUI::set(
    page, id.c_str(),
    GUI::Text{String(BOARD::shut(stand.root, stand.fold) ? ::SHUT : ::OPENED)});
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::caret(const String &id) -> String {
  return id + "." + ::FOLDED;
}

void SOUND::VIEWS::ARRANGEMENT::carets(const Vector<Stand> &stands) {
  if (VIEWS::reborn(::born())) ::stood().clear();
  if (stands.size() != ::stood().size()) ::build(stands);
  ::stood().clear();
  for (const Stand &stand : stands) ::stood().push_back(stand.id);
  for (Whole row = 0; row < stands.size(); ++row) ::laid(stands[row], row);
}
