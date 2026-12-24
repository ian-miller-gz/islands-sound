// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../commands.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.landed.hpp"
#include "commands.landed.landing.hpp"

namespace {
using namespace SOUND;

using COMMANDS::LANDED::Landing;
using COMMANDS::LANDED::Lanes;
using CONTROL::Arm;

auto heard(const CONTROL::Take &take, Whole pass) -> Lanes {
  const Whole size = take.sound.heard[0].size();
  const auto seat = [&](Whole elapsed) {
    return std::min(CONTROL::moved(elapsed, -take.shift), size);
  };
  const Whole from = pass == 0 ? 0 : seat(take.passes[pass].elapsed);
  const Whole to = pass + 1 < take.passes.size()
                     ? seat(CONTROL::ended(take, pass))
                     : size;
  const Whole late = pass == 0 && take.shift < 0 ? Whole(-take.shift) : 0;
  Lanes lanes;
  for (const Vector<Float> &channel : take.sound.heard) {
    lanes.emplace_back(late, 0.0f);
    lanes.back().insert(
      lanes.back().end(), channel.begin() + Integer(from),
      channel.begin() + Integer(std::max(from, to)));
  }
  return lanes;
}

void brought(
  Vector<Landing> &landings, const CONTROL::Take &take, const Arm &on) {
  const Whole before = take.shift > 0 ? Whole(take.shift) : 0;
  for (Whole pass = 0; pass < take.passes.size(); ++pass)
    COMMANDS::LANDED::summed(
      COMMANDS::LANDED::onto(landings, on, take.passes[pass].at),
      ::heard(take, pass), pass == 0 ? before : 0);
}

void crossed(
  Vector<Landing> &landings, const CONTROL::Take &take, Whole source,
  const Arm &on) {
  for (const JOURNAL::Run &run : take.sound.mixed)
    if (run.source == source)
      COMMANDS::LANDED::summed(
        COMMANDS::LANDED::onto(landings, on, run.at), run.lanes, 0);
}

auto fed(const CONTROL::Take &take, const CONTROL::Seat &seat) -> Flag {
  if (seat.kind != KIND::AUDIO) return false;
  if (seat.source == NONE) return COMMANDS::LANDED::signalled(take.sound.heard);
  return std::ranges::any_of(take.sound.mixed, [&](const JOURNAL::Run &run) {
    return run.source == seat.source && COMMANDS::LANDED::signalled(run.lanes);
  });
}

auto mixed(CONTROL::Take &take) -> Vector<Landing> {
  Vector<Landing> landings;
  for (Whole row = 0; row < take.seats.size(); ++row) {
    const CONTROL::Seat seat = take.seats[row];
    if (!::fed(take, seat)) continue;
    const Arm on = COMMANDS::LANDED::seated(take, row);
    if (on.lane == NONE) continue;
    if (seat.source == NONE)
      ::brought(landings, take, on);
    else
      ::crossed(landings, take, seat.source, on);
  }
  return landings;
}

void land(const Landing &fall) {
  if (fall.lanes.empty() || fall.lanes[0].size() <= fall.from) return;
  const Whole stock = INVENTORY::add(
    std::format(COMMANDS::LANDED::NAMED, INVENTORY::held().stocks.size()),
    KIND::AUDIO);
  if (stock == NONE) return;
  INVENTORY::take(stock, fall.lanes);
  const Whole frames = fall.lanes[0].size() - fall.from;
  COMMANDS::covered(fall.on.track, fall.on.lane, fall.at, fall.at + frames);
  TIMELINE::place(
    INVENTORY::held(), fall.on.track, fall.on.lane,
    {.stock = stock, .at = fall.at, .from = fall.from, .frames = frames});
}

}  // namespace

void SOUND::COMMANDS::LANDED::sounded(CONTROL::Take &take) {
  for (const Landing &fall : ::mixed(take)) ::land(fall);
}
