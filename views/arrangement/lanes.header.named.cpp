// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../views.letters.hpp"
#include "../views.routes.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot LABELED = "label";
constexpr STRING::Hot INK = "ink";
constexpr STRING::Hot RESTED = "rested";
constexpr Float GAP = 2.0f;
constexpr Float STRIPED = (BOARD::CABLE - BOARD::LINE) / 2.0f;

struct Spot {
  GUI::Position at;
  GUI::Extent extent;
};

auto worn(STRING::Hot kind) -> STRING::Hot {
  return KIND::resting(KIND::meant(kind)) ? ::RESTED : ::INK;
}

auto striped(const BOARD::Stand &stand, Whole row) -> Spot {
  const Flag lost = VIEWS::routed(stand.track, stand.lane).lost;
  const Float west = BOARD::INSET + (lost ? BOARD::FLOOR + ::GAP : 0.0f);
  return {
    {west, BOARD::rail(row) + ::STRIPED},
    {BOARD::HEAD::EAST - BOARD::CABLE - west, BOARD::LINE}};
}

auto headed(Whole row) -> Spot {
  return {
    {BOARD::INSET, BOARD::rail(row) + BOARD::HEAD::TYPE},
    {BOARD::NAMED, BOARD::LINE}};
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::cell(const String &id) -> String {
  return id + "." + ::LABELED;
}

void SOUND::VIEWS::ARRANGEMENT::naming(const String &id) {
  const GUI::Handle page = VIEWS::document();
  const String label = cell(id);
  BOARDS::place(page, board().c_str(), "label", label, {}, {NAMED, LINE});
  GUI::set(page, label.c_str(), GUI::Style{::INK});
  GUI::set(page, label.c_str(), GUI::Size{FLOOR});
  GUI::NGA::set(
    page, label.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, label.c_str(), GUI::Depth{CREST});
}

void SOUND::VIEWS::ARRANGEMENT::named(const Stand &stand, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const String label = cell(stand.id);
  const Flag roomy = stand.laden || depth(row) >= SHUT;
  const Flag said = roomy || stand.bare;
  const ::Spot spot = roomy ? ::headed(row) : ::striped(stand, row);
  GUI::set(page, label.c_str(), spot.at);
  GUI::set(page, label.c_str(), spot.extent);
  GUI::set(page, label.c_str(), GUI::Style{::worn(stand.kind)});
  LETTERS::fit(
    page, label.c_str(),
    said ? TEXT::get(KIND::shown(KIND::meant(stand.kind))) : String());
}
