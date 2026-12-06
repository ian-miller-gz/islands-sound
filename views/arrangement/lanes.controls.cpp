// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot FOLDED = "fold";
constexpr Float CARET = 12.0f;

struct Folded {
  String track, lane;
};

Vector<Folded> folded;

VIEWS::Sided<Vector<VIEWS::ARRANGEMENT::Stand>> stood;
VIEWS::Sided<Whole> born;

auto caret(const String &id) -> String { return id + "." + ::FOLDED; }

auto seated(Whole row) -> Float {
  return VIEWS::ARRANGEMENT::rail(row) + VIEWS::ARRANGEMENT::CURB +
         VIEWS::ARRANGEMENT::PAD;
}

void fold(const String &track, const String &lane) {
  for (Whole at = 0; at < ::folded.size(); ++at)
    if (::folded[at].track == track && ::folded[at].lane == lane)
      return (void)::folded.erase(::folded.begin() + at);
  ::folded.push_back({track, lane});
}

void settle(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  Vector<Folded> kept;
  for (const Folded &fold : ::folded)
    for (const VIEWS::ARRANGEMENT::Stand &stand : stands)
      if (stand.root == fold.track && stand.fold == fold.lane) {
        kept.push_back(fold);
        break;
      }
  ::folded = kept;
}

void door(const String &id) {
  const GUI::Handle page = VIEWS::document();
  for (const String &part : {::caret(id), VIEWS::ARRANGEMENT::armer(id)}) {
    const Float side =
      part == VIEWS::ARRANGEMENT::armer(id) ? VIEWS::ARRANGEMENT::ARM : ::CARET;
    BOARDS::place(
      page, VIEWS::ARRANGEMENT::board().c_str(), "button", part, {},
      {side, side});
    GUI::NGA::set(
      page, part.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
    GUI::set(page, part.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::CREST});
  }
}

void build(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = stands.size(); row < ::stood().size(); ++row)
    for (const String &part :
         {::caret(::stood()[row].id), VIEWS::ARRANGEMENT::armer(::stood()[row].id)})
      GUI::NODES::remove(page, part.c_str());
  for (Whole row = ::stood().size(); row < stands.size(); ++row)
    ::door(stands[row].id);
}

void carets(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = 0; row < stands.size(); ++row) {
    const String id = ::caret(stands[row].id);
    GUI::set(
      page, id.c_str(),
      GUI::Position{
        VIEWS::ARRANGEMENT::GUTTER - ::CARET - VIEWS::ARRANGEMENT::INSET,
        ::seated(row)});
    GUI::set(page, id.c_str(), GUI::Visibility{stands[row].laden});
    GUI::set(
      page, id.c_str(),
      GUI::Text{
        VIEWS::ARRANGEMENT::shut(stands[row].root, stands[row].fold)
          ? String("+")
          : String("-")});
  }
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::shut(const String &track, const String &lane)
  -> Flag {
  for (const Folded &fold : ::folded)
    if (fold.track == track && fold.lane == lane) return true;
  return false;
}

void SOUND::VIEWS::ARRANGEMENT::doors() {
  const GUI::Handle page = document();
  for (const Stand &stand : ::stood()) {
    if (GUI::GET::clicked(page, ::caret(stand.id).c_str()))
      ::fold(stand.root, stand.fold);
    if (GUI::GET::clicked(page, armer(stand.id).c_str())) arm(stand);
  }
}

void SOUND::VIEWS::ARRANGEMENT::doors(const Vector<Stand> &stands) {
  ::settle(stands);
  if (VIEWS::reborn(::born())) ::stood().clear();
  if (stands.size() != ::stood().size()) ::build(stands);
  ::stood() = stands;
  ::carets(stands);
  arms(stands);
  hushes(stands);
}
