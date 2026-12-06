// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../transport.hpp"
#include "arrangement.internal.hpp"
#include "keys.internal.hpp"

void SOUND::VIEWS::ARRANGEMENT::divide(GUI::Handle) {
  const Whole at = TRANSPORT::marker().position;
  Vector<Placement> seats;
  for (const Whole row : chosen()) {
    const Box &box = boxes()[row];
    seats.push_back(
      {.track = box.track, .lane = box.lane, .placement = box.placement});
  }
  COMMANDS::split(seats, at);
  chosen({});
}

void SOUND::VIEWS::ARRANGEMENT::rename(GUI::Handle page) {
  const Vector<Whole> rows = chosen();
  if (!rows.empty()) rename(page, rows.front());
}
