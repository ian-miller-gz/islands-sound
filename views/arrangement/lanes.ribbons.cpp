// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../views.letters.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot STEM = "ribbon";
constexpr STRING::Hot INK = "ink";
constexpr Float LETTER = 15.0f;
constexpr Float AIR = 4.0f;
constexpr Float WIDE = BOARD::HEAD::MUTE - AIR - BOARD::INSET;

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;

void label(GUI::Handle page, const String &id) {
  BOARDS::place(
    page, BOARD::board().c_str(), "label", id, {}, {::WIDE, ::LETTER});
  GUI::set(page, id.c_str(), GUI::Style{::INK});
  GUI::set(page, id.c_str(), GUI::Size{::LETTER});
  GUI::set(page, id.c_str(), GUI::Depth{BOARD::CREST});
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = count; row < ::stood(); ++row) {
    GUI::NODES::remove(page, BOARD::ribbon(row).c_str());
    for (const String &id : BOARD::hushers(row))
      GUI::NODES::remove(page, id.c_str());
  }
  for (Whole row = ::stood(); row < count; ++row) {
    ::label(page, BOARD::ribbon(row));
    BOARD::hang(row);
  }
  ::stood() = count;
}

void seat(GUI::Handle page, const BOARD::Ribbon &run, Whole row) {
  const String id = BOARD::ribbon(row);
  GUI::set(
    page, id.c_str(),
    GUI::Position{BOARD::INSET, run.top + (BOARD::TITLE - ::LETTER) / 2.0f});
  VIEWS::LETTERS::fit(page, id.c_str(), run.name);
  BOARD::hushes(run, row);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::ribbon(Whole row) -> String {
  return std::format("{}.{}.{}", board(), ::STEM, row);
}

auto SOUND::VIEWS::ARRANGEMENT::doored(const String &id) -> Flag {
  for (Whole row = 0; row < ::stood(); ++row)
    if (std::ranges::count(hushers(row), id) > 0) return true;
  return false;
}

void SOUND::VIEWS::ARRANGEMENT::names() {
  const GUI::Handle page = VIEWS::document();
  const Vector<Ribbon> runs = ribbons();
  if (VIEWS::reborn(::born())) ::stood() = 0;
  if (runs.size() != ::stood()) ::build(runs.size());
  for (Whole row = 0; row < runs.size(); ++row) ::seat(page, runs[row], row);
  wear();
}
