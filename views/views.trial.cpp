// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.trial.hpp"

namespace {

Flag standing = false;
GUI::Theme kept = GUI::LIGHT;
GUI::Theme tried = GUI::LIGHT;

}  // namespace

void SOUND::VIEWS::TRIAL::wear(GUI::Theme shade) {
  if (!::standing) ::kept = GUI::GET::theme();
  ::standing = true;
  ::tried = shade;
  VIEWS::shaded(shade);
}

auto SOUND::VIEWS::TRIAL::standing() -> Flag { return ::standing; }

auto SOUND::VIEWS::TRIAL::kept() -> GUI::Theme { return ::kept; }

void SOUND::VIEWS::TRIAL::restore() {
  if (!::standing) return;
  if (::tried != ::kept || GUI::GET::theme() != ::kept) VIEWS::shaded(::kept);
  ::standing = false;
}

void SOUND::VIEWS::TRIAL::release() { ::standing = false; }
