// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "acts.internal.hpp"
#include "arrangement.opened.hpp"
#include "keys.internal.hpp"
#include "stroke.internal.hpp"

void SOUND::VIEWS::ARRANGEMENT::keys() {
  const GUI::Handle page = VIEWS::document();
  opened(page);
  renaming(page);
  if (abandoned()) return;
  const INPUT::KEYS::Event key = VIEWS::struck();
  if (VIEWS::journaled(key)) return;
  acted(page, key);
}
