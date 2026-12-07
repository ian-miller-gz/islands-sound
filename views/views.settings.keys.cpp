// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../text.hpp"
#include "views.hotkeys.hpp"

namespace {
using namespace SOUND;
namespace HOTKEYS = SOUND::VIEWS::HOTKEYS;

constexpr STRING::Hot LIST = "settings.keys";
constexpr STRING::Hot ROW = "{}.{}";
constexpr STRING::Hot CELL = "{}.{}.{}";
constexpr STRING::Hot FAMILY = "family", ACT = "act", CHORD = "chord";
constexpr Char GAP = ' ', JOIN = '-';

auto rows() -> const Vector<HOTKEYS::Row> & {
  static const Vector<HOTKEYS::Row> listed = HOTKEYS::listed();
  return listed;
}

auto keyed(String act) -> String {
  std::ranges::replace(act, ::GAP, ::JOIN);
  return act;
}

void lettered(GUI::Handle page, Whole cell, STRING::Hot part, String text) {
  const String id = std::format(::CELL, ::LIST, cell, part);
  GUI::set(page, id.c_str(), GUI::Text{std::move(text)});
}

}  // namespace

void SOUND::VIEWS::HOTKEYS::stood(GUI::Handle page) {
  GUI::set(page, ::LIST, GUI::Rows{::rows().size()});
}

void SOUND::VIEWS::HOTKEYS::turned(GUI::Handle page) {
  const Vector<HOTKEYS::Row> &listed = ::rows();
  const Whole first = GUI::GET::first(page, ::LIST);
  for (Whole cell = 0; first + cell < listed.size(); ++cell) {
    const String id = std::format(::ROW, ::LIST, cell);
    if (!GUI::GET::visibility(page, id.c_str())) break;
    const HOTKEYS::Row &row = listed[first + cell];
    const String family = std::format(::ROW, ::LIST, row.family);
    ::lettered(page, cell, ::FAMILY, TEXT::get(family));
    const String act = std::format(::ROW, family, ::keyed(row.act));
    ::lettered(page, cell, ::ACT, TEXT::get(act));
    ::lettered(page, cell, ::CHORD, HOTKEYS::spelled(row.chord));
  }
}
