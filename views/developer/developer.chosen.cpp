// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.internal.hpp"
#include "developer.internal.hpp"

namespace {
using namespace SOUND;

VIEWS::DEVELOPER::Control control;

}  // namespace

auto SOUND::VIEWS::DEVELOPER::chosen() -> const Control & { return ::control; }

void SOUND::VIEWS::DEVELOPER::choose(const Control &control) {
  if (::control == control) return;
  PROPOSALS::settle();
  ::control = control;
  if (const GUI::Handle panel = DEVELOPER::panel(); panel != GUI::NONE)
    GUI::edit(panel, "");
}

auto SOUND::VIEWS::DEVELOPER::page(const Control &control) -> GUI::Handle {
  return control.below ? SPLIT::second() : sheet();
}
