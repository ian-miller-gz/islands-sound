// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../views.internal.hpp"
#include "arrangement.face.hpp"
#include "arrangement.internal.hpp"
#include "minimap.hpp"

namespace {
using namespace SOUND;

constexpr Float HALF = 0.5f;
constexpr Float ORIGIN = 0.0f;

VIEWS::Sided<Whole> born;

void derive(GUI::Handle page, const String &id, Float wide) {
  const Float field = VIEWS::ARRANGEMENT::scaled();
  const Float scale = field * VIEWS::ARRANGEMENT::RATIO;
  if (scale <= ::ORIGIN || wide <= ::ORIGIN) return;
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Zoom{scale});
  if (!GUI::NGA::GET::stroked(page, id.c_str()).board.empty()) return;
  const String board = VIEWS::ARRANGEMENT::board();
  const Float centre = GUI::NGA::GET::pan(page, board.c_str()).x +
                       VIEWS::ARRANGEMENT::window() * ::HALF;
  const Float west = std::max(
    -VIEWS::ARRANGEMENT::GUTTER / field, centre - wide / scale * ::HALF);
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pan{west, ::ORIGIN});
}

void strolled(GUI::Handle page, const String &id) {
  const GUI::NGA::Ask stroke = GUI::NGA::GET::stroked(page, id.c_str());
  if (stroke.board.empty()) return;
  VIEWS::wandered();
  const String board = VIEWS::ARRANGEMENT::board();
  const GUI::NGA::Pan held = GUI::NGA::GET::pan(page, board.c_str());
  GUI::NGA::set(
    page, board.c_str(),
    GUI::NGA::Pan{stroke.x - VIEWS::ARRANGEMENT::window() / 2.0f, held.y});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::minimap() {
  const GUI::Handle page = document();
  const String id = map();
  const Float wide = GUI::GET::measured(page, id.c_str()).w;
  const Flag fresh = VIEWS::reborn(::born());
  ::strolled(page, id);
  ::derive(page, id, wide);
  MINIMAP::lines(fresh);
  VIEWS::marked(id, across);
  slider();
}

void SOUND::VIEWS::ARRANGEMENT::spare(GUI::Handle page, Float east) {
  const String id = map();
  const GUI::Extent held = GUI::GET::extent(page, id.c_str());
  if (held.w != east) GUI::set(page, id.c_str(), GUI::Extent{east, held.h});
}
