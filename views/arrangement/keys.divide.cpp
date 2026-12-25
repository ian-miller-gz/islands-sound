// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../transport.hpp"
#include "../lane/lane.mark.hpp"
#include "choice.internal.hpp"
#include "keys.internal.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

auto under(const VIEWS::LANE::Mark &mark, Whole at) -> Vector<Placement> {
  const Vector<Clip> &spans = TIMELINE::spans(mark.track, mark.lane);
  for (Whole row = 0; row < spans.size(); ++row)
    if (at > spans[row].at && at < spans[row].at + spans[row].frames)
      return {{.track = mark.track, .lane = mark.lane, .placement = row}};
  return {};
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::divide(GUI::Handle) {
  const Whole at = TRANSPORT::marker().position;
  Vector<Placement> seats;
  for (const Whole row : chosen()) {
    const Box &box = boxes()[row];
    seats.push_back(
      {.track = box.track, .lane = box.lane, .placement = box.placement});
  }
  if (seats.empty()) seats = ::under(LANE::marked(), at);
  COMMANDS::AWAIT::split(seats, at);
  chosen({});
}

void SOUND::VIEWS::ARRANGEMENT::rename(GUI::Handle page) {
  const Vector<Whole> rows = chosen();
  if (!rows.empty()) rename(page, rows.front());
}
