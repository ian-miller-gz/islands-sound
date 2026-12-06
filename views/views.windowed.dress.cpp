// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "views.internal.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float EDGE = 8.0f, NORTH = 0.0f;
constexpr STRING::Hot HIDDEN[] = {"column", "deck", "views.pop", "split.pop"};
constexpr STRING::Hot WEST[] = {"header", "split.lower", "split.upper",
                                "main",   "split.focus", "split.outline",
                                "split"};
constexpr STRING::Hot HEADER = "header";
constexpr STRING::Hot MAIN = "main";
static_assert(SOUND::KIND::named(HIDDEN) && SOUND::KIND::named(WEST));

Flag worn = false;

void seated(GUI::Handle page, STRING::Hot id, GUI::Position at) {
  const GUI::Position stood = GUI::GET::position(page, id);
  if (stood.x != at.x || stood.y != at.y) GUI::set(page, id, at);
}

}  // namespace

auto SOUND::VIEWS::WINDOWS::dressed() -> Flag& { return ::worn; }

void SOUND::VIEWS::WINDOWS::dress(GUI::Handle page) {
  if (::worn) return;
  for (STRING::Hot id : ::HIDDEN) GUI::set(page, id, GUI::Visibility{false});
  for (STRING::Hot id : ::WEST)
    ::seated(page, id, {::EDGE, GUI::GET::position(page, id).y});
  const Float strip = GUI::GET::extent(page, STRIP).h;
  ::seated(page, STRIP, {GUI::GET::position(page, STRIP).x, ::NORTH});
  ::seated(page, ::HEADER, {::EDGE, ::NORTH});
  ::seated(page, ::MAIN, {::EDGE, strip + ::EDGE});
  ::worn = true;
}
