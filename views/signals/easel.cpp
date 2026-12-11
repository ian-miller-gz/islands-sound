// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "signals.bend.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;

Whole wrote = 0;

void filled(GUI::Handle page, const GUI::SAC::STROKE::Gesture &gesture) {
  if (!VIEWS::SIGNALS::continuous()) {
    if (gesture.opened) VIEWS::SIGNALS::drawn({gesture.from.cell});
    return;
  }
  const Whole stands = VIEWS::SIGNALS::EASEL::standing();
  if (stands == NONE)
    return VIEWS::SIGNALS::drawn(GUI::SAC::STROKE::GET::laid(page));
  VIEWS::SIGNALS::spanned(
    gesture.from.cell, gesture.to.cell, VIEWS::SIGNALS::shapes()[stands].shape);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::easel() {
  const GUI::Handle page = document();
  EASEL::doors();
  EASEL::stand(page);
  if (!EASEL::drawing()) return;
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) return;
  if (gesture.opened) begun();
  ::filled(page, gesture);
  preview(gesture);
  if (gesture.closed) ::wrote = landed();
}

void SOUND::VIEWS::SIGNALS::easel(SHELL::Session &session) {
  const STRING::Cold mode = GUI::SAC::STROKE::GET::mode(document());
  session.print(
    std::format(
      "easel mode {} laid {}", mode.empty() ? String("select") : String(mode),
      ::wrote));
  preview(session);
}
