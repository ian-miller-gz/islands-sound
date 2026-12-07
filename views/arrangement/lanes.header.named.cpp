// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LABELED = "label";
constexpr STRING::Hot INK = "muted";
constexpr STRING::Hot STRONG = "ink";
constexpr STRING::Hot RESTED = "rested";
constexpr Float LETTER = 12.0f;
constexpr Float LIFT = 2.0f;

auto worn(STRING::Hot kind, Flag roomy) -> STRING::Hot {
  if (KIND::resting(KIND::meant(kind))) return ::RESTED;
  return roomy ? ::INK : ::STRONG;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::cell(const String &id) -> String {
  return id + "." + ::LABELED;
}

void SOUND::VIEWS::ARRANGEMENT::naming(const String &id) {
  const GUI::Handle page = VIEWS::document();
  const String label = cell(id);
  BOARDS::place(page, board().c_str(), "label", label, {}, {NAMED, ::LETTER});
  GUI::set(page, label.c_str(), GUI::Style{::INK});
  GUI::set(page, label.c_str(), GUI::Size{::LETTER});
  GUI::NGA::set(
    page, label.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, label.c_str(), GUI::Depth{CREST});
}

void SOUND::VIEWS::ARRANGEMENT::named(const Stand &stand, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const String label = cell(stand.id);
  const Flag roomy = stand.laden || depth(row) >= SHUT;
  const Flag said = roomy || stand.bare;
  GUI::set(
    page, label.c_str(),
    GUI::Position{INSET, rail(row) + (roomy ? CURB + PAD : -::LIFT)});
  GUI::set(page, label.c_str(), GUI::Size{roomy ? ::LETTER : SMALL});
  GUI::set(page, label.c_str(), GUI::Style{::worn(stand.kind, roomy)});
  GUI::set(
    page, label.c_str(),
    GUI::Text{
      said ? TEXT::get(KIND::shown(KIND::meant(stand.kind))) : String()});
}
