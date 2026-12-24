// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "../../text.hpp"
#include "../views.glyphs.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot FOLDED = "fold";
constexpr STRING::Hot ICON = "icon";
constexpr STRING::Hot SHUT = VIEWS::GLYPH::FOLDED;
constexpr STRING::Hot OPENED = VIEWS::GLYPH::UNFOLDED;
constexpr STRING::Hot FOLDS = "lane.fold", ARMS = "lane.arm";

VIEWS::Sided<VIEWS::Pool> pool;

void hung(const String &id) {
  const GUI::Handle page = VIEWS::document();
  for (const String &part : {BOARD::caret(id), BOARD::armer(id)}) {
    const Float side = part == BOARD::armer(id) ? BOARD::ARM : BOARD::SIDE;
    BOARDS::place(
      page, BOARD::board().c_str(), "button", part, {}, {side, side});
    GUI::NGA::set(
      page, part.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
    GUI::set(page, part.c_str(), GUI::Depth{BOARD::CREST});
  }
  GUI::set(page, BOARD::caret(id).c_str(), GUI::Style{::ICON});
  GUI::set(page, BOARD::caret(id).c_str(), GUI::Size{BOARD::FLOOR});
  GUI::TIP::note(
    page, BOARD::caret(id).c_str(),
    TEXT::get(String(::FOLDS) + GUI::TIP::HINT));
  GUI::TIP::note(
    page, BOARD::armer(id).c_str(), TEXT::get(String(::ARMS) + GUI::TIP::HINT));
}

void dropped(const String &id) {
  for (const String &part : {BOARD::caret(id), BOARD::armer(id)})
    GUI::NODES::remove(VIEWS::document(), part.c_str());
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
  pooled(::pool(), stands.size(), {::hung, ::dropped});
  for (Whole row = 0; row < stands.size(); ++row) ::laid(stands[row], row);
}
