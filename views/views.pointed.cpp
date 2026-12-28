// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/window/backend.hpp>

#include "views.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ENDS[] = {".grip", ".endwest", ".endeast"};

auto plate(const String &rest) -> Flag {
  return !rest.empty() && std::ranges::all_of(rest, [](char letter) {
    return letter >= '0' && letter <= '9';
  });
}

}  // namespace

void SOUND::VIEWS::pointed(
  GUI::Handle page, const String &board, Flag carries) {
  const String hover(GUI::GET::hover(page));
  if (!hover.starts_with(board + ".")) return;
  for (const STRING::Hot end : ::ENDS)
    if (hover.ends_with(end)) return GUI::wear(page, WINDOW::ACROSS);
  if (carries && ::plate(hover.substr(board.size() + 1)))
    GUI::wear(page, WINDOW::MOVE);
}

void SOUND::VIEWS::shaped(GUI::Handle page, const String &id, Whole shape) {
  if (id == GUI::GET::hover(page)) GUI::wear(page, shape);
}

auto SOUND::VIEWS::pointing() -> STRING::Hot {
  constexpr STRING::Hot SHAPES[] = {"arrow", "caret", "across", "down", "move"};
  return SHAPES[WINDOW::GET::shape()];
}
