// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/tip.hpp>

#include "../views.letters.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr Float SHARE = 0.5f;

auto inset(GUI::Handle page) -> Float {
  const String name = String(VIEWS::RIG::PATTERN) + "." + RACK::NAMED;
  return GUI::GET::position(page, name.c_str()).x;
}

}  // namespace

auto SOUND::VIEWS::RACK::column(
  GUI::Handle page, const Vector<Row> &wanted, Float wide) -> Float {
  Whole widest = 0;
  for (const Row &row : wanted)
    if (!head(row)) widest = std::max(widest, UNICODE::columns(titled(row)));
  const Float run =
    Float(widest) * LETTERS::ADVANCE * RIG::LETTER + ::inset(page) + RIG::AIR;
  return std::min(run, ::SHARE * wide);
}

auto SOUND::VIEWS::RACK::cut(GUI::Handle page, const Row &row, Float column)
  -> String {
  return LETTERS::cropped(
    titled(row), column - ::inset(page) - RIG::AIR, RIG::LETTER);
}

void SOUND::VIEWS::RACK::title(
  GUI::Handle page, const String &cell, const Row &row, Float column) {
  const String id = cell + "." + NAMED;
  const String whole = titled(row);
  const String shown = cut(page, row, column);
  GUI::set(page, id.c_str(), GUI::Text{shown});
  GUI::TIP::note(page, id.c_str(), shown == whole ? String() : whole);
}
