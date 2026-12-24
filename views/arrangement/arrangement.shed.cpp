// SPDX-License-Identifier: AGPL-3.0-or-later
#include "arrangement.internal.hpp"
#include "notches.internal.hpp"
#include "sketch.internal.hpp"

void SOUND::VIEWS::ARRANGEMENT::shed() {
  SHED::sketch();
  SHED::notches();
}
