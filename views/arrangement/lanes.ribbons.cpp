// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../levels/levels.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot STEM = "ribbon";
constexpr STRING::Hot INK = "ink";
constexpr Float LETTER = 15.0f;
constexpr Float AIR = 4.0f;
constexpr Float WIDE = BOARD::HEAD::MUTE - AIR - BOARD::INSET;

VIEWS::Sided<VIEWS::Pool> pool;

auto doors(Whole row) -> Vector<String> {
  Vector<String> ids = BOARD::hushers(row);
  for (const String &id : BOARD::LEVEL::doors(row)) ids.push_back(id);
  return ids;
}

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
  for (Whole row = count; row < ::pool().stood; ++row) {
    GUI::NODES::remove(page, BOARD::ribbon(row).c_str());
    for (const String &id : ::doors(row)) GUI::NODES::remove(page, id.c_str());
  }
  for (Whole row = ::pool().stood; row < count; ++row) {
    ::label(page, BOARD::ribbon(row));
    BOARD::hang(row);
    BOARD::LEVEL::hang(row);
  }
  VIEWS::built(::pool(), count);
}

void seat(GUI::Handle page, const BOARD::Ribbon &run, Whole row) {
  const String id = BOARD::ribbon(row);
  GUI::set(
    page, id.c_str(),
    GUI::Position{BOARD::INSET, run.top + (BOARD::TITLE - ::LETTER) / 2.0f});
  VIEWS::LETTERS::fit(page, id.c_str(), run.name);
  BOARD::hushes(run, row);
  BOARD::LEVEL::run(run, row);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::ribbon(Whole row) -> String {
  return std::format("{}.{}.{}", board(), ::STEM, row);
}

auto SOUND::VIEWS::ARRANGEMENT::doored(const String &id) -> Flag {
  for (Whole row = 0; row < ::pool().stood; ++row)
    if (std::ranges::count(::doors(row), id) > 0) return true;
  return false;
}

void SOUND::VIEWS::ARRANGEMENT::names() {
  const GUI::Handle page = VIEWS::document();
  const Vector<Ribbon> runs = ribbons();
  reborn(::pool());
  if (runs.size() != ::pool().stood) ::build(runs.size());
  for (Whole row = 0; row < runs.size(); ++row) ::seat(page, runs[row], row);
  LEVELS::closed(page);
  wear();
}
