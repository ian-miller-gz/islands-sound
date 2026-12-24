// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>

#include "../../history.hpp"
#include "piano.easel.hpp"
#include "piano.paper.hpp"

namespace {
using namespace SOUND;

constexpr Float STILL = 0.0f;
constexpr STRING::Hot PICKS = "select", EDITS = "edit";

Flag stroking = false;

void stroked(Flag standing) {
  if (standing == ::stroking) return;
  ::stroking = standing;
  if (standing)
    HISTORY::begin();
  else
    HISTORY::end();
}

auto drawing() -> Flag {
  return VIEWS::ROLL::MODE::held() == VIEWS::ROLL::MODE::DRAW;
}

auto worded(GUI::Handle page) -> String {
  if (VIEWS::ROLL::MODE::editing()) return ::EDITS;
  const STRING::Cold mode = GUI::SAC::STROKE::GET::mode(page);
  return mode.empty() ? String(::PICKS) : String(mode);
}

auto railed() -> Float {
  const Float scale = VIEWS::ROLL::scaled();
  const Float margin = VIEWS::ROLL::margin();
  return scale > ::STILL ? margin / scale : margin;
}

}  // namespace

auto SOUND::VIEWS::ROLL::EASEL::fielded(GUI::Handle page, Float x) -> Flag {
  const Float west =
    GUI::NGA::GET::pan(page, VIEWS::ROLL::board().c_str()).x + ::railed();
  return x >= west;
}

void SOUND::VIEWS::ROLL::easel() {
  const GUI::Handle page = document();
  EASEL::doors();
  EASEL::stand(page);
  EASEL::ghost(page, ::drawing());
  if (!::drawing()) return ::stroked(false);
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) return ::stroked(false);
  if (!EASEL::fielded(page, gesture.from.at.x)) return ::stroked(false);
  if (gesture.opened) {
    ::stroked(true);
    begun(page, gesture.from.cell);
  }
  const Flag rubbed =
    gesture.closed && ended(page, gesture.to.cell, gesture.dragged);
  if (!rubbed) painted(page, GUI::SAC::STROKE::GET::laid(page));
  if (gesture.closed) ::stroked(false);
}

void SOUND::VIEWS::ROLL::easel(SHELL::Session &session) {
  session.print(std::format("easel mode {}", ::worded(document())));
  if (::drawing()) EASEL::ghost(session);
}
