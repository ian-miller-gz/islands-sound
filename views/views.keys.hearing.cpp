// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.keys.hpp"
#include "views.split.regions.hpp"

SOUND::VIEWS::Hearing::Hearing(Whole region) : before(listening()) {
  listen(before && SPLIT::focused() == region);
}

SOUND::VIEWS::Hearing::~Hearing() { listen(before); }
