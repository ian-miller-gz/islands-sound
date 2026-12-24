// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "easel.draft.hpp"
#include "signals.panel.hpp"
#include "signals.runs.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;

Whole wrote = 0;

void filled(const GUI::SAC::STROKE::Gesture &gesture) {
  const GUI::Position &from = gesture.from.at;
  if (gesture.opened) SIGNALS::DRAFT::open(from);
  if (!SIGNALS::continuous()) return;
  if (gesture.shift) return SIGNALS::DRAFT::span(from, gesture.to.at);
  SIGNALS::DRAFT::walk(gesture.to.at);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::easel() {
  EASEL::doors();
  EASEL::stand(document());
  if (!EASEL::drawing()) return;
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) return;
  if (gesture.opened) begun();
  ::filled(gesture);
  preview(gesture);
  if (gesture.closed) ::wrote = landed();
}

void SOUND::VIEWS::SIGNALS::easel(SHELL::Session &session) {
  const STRING::Cold mode = GUI::SAC::STROKE::GET::mode(document());
  session.print(
    std::format(
      "easel mode {} laid {}", mode.empty() ? String("select") : String(mode),
      ::wrote));
  EASEL::doors(session);
  preview(session);
}
