// SPDX-License-Identifier: AGPL-3.0-or-later
#include "developer.node.hpp"
#include "developer.sheet.hpp"

auto SOUND::VIEWS::DEVELOPER::NODE::named(const String &key)
  -> PROPOSALS::Change {
  return {.what = PROPOSALS::NODE, .id = SHEET::cell(chosen().id), .key = key};
}

auto SOUND::VIEWS::DEVELOPER::NODE::look() -> GUI::Look {
  const Control &control = chosen();
  return GUI::GET::look(DEVELOPER::page(control), control.id.c_str());
}

void SOUND::VIEWS::DEVELOPER::NODE::shift(Float across, Float down) {
  const auto step = [](const String &key, Float by) {
    Float at = 0.0f;
    if (by != 0.0f && number(shown(key), at)) turn(key, number(at + by));
  };
  const Whole pins = look().properties.pins;
  const Flag wide = (pins & GUI::EDGE::LEFT) && (pins & GUI::EDGE::RIGHT);
  const Flag tall = (pins & GUI::EDGE::TOP) && (pins & GUI::EDGE::BOTTOM);
  step(X, across);
  step(Y, down);
  if (wide) step(W, -across);
  if (tall) step(H, -down);
}

void SOUND::VIEWS::DEVELOPER::NODE::restore() {
  const String id = SHEET::cell(chosen().id);
  for (Whole row = PROPOSALS::held().size(); row-- > 0;) {
    const PROPOSALS::Change &change = PROPOSALS::held()[row];
    if (change.what == PROPOSALS::NODE && change.id == id)
      PROPOSALS::propose({change.what, "", id, change.key, "", change.before});
  }
}
