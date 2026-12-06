// SPDX-License-Identifier: AGPL-3.0-or-later
#include "signals.bend.hpp"
#include "signals.events.hpp"
#include "signals.overridden.hpp"

void SOUND::VIEWS::SIGNALS::shed() {
  SHED::plates();
  SHED::segments();
  SHED::repeats();
  SHED::handles();
  SHED::grid();
  SHED::head();
  SHED::rail();
  SHED::range();
  SHED::ends();
  SHED::ruler();
  SHED::restore();
  EVENTS::shed();
}
