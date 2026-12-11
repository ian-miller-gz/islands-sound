// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/tip.hpp>

#include "views.internal.hpp"
#include "views.menu.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::MENU::ROWS;

VIEWS::WINDOWS::Each<Vector<String>> held;

auto line(Whole row) -> String {
  const Vector<String> &lines = ::held();
  if (row >= VIEWS::MENU::raised().said.size() || lines.empty()) return {};
  if (lines.size() == 1) return lines.front();
  return row < lines.size() ? lines[row] : String();
}

}  // namespace

void SOUND::VIEWS::MENU::tips(const Vector<String> &lines) { ::held() = lines; }

void SOUND::VIEWS::MENU::noted(GUI::Handle page) {
  if (page == GUI::NONE) return;
  const Whole first = GUI::GET::first(page, ROWS);
  const Whole shown =
    std::max(GUI::GET::window(page, ROWS), raised().said.size());
  for (Whole row = 0; row < shown; ++row) {
    const String cell = std::format("{}.{}", ROWS, row);
    GUI::TIP::note(page, cell.c_str(), ::line(first + row));
  }
}
