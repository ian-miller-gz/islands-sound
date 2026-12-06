// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <format>
#include <tuple>

#include "../commands.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "commands.offer.hpp"
#include "commands.split.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

constexpr STRING::Hot COMMAND = "split";
constexpr STRING::Hot HELP = "splits clip, states last split";
constexpr STRING::Hot USAGE = "split <track> <lane> <placement> <at>";
constexpr STRING::Hot LINE = "split track {} lane {} placement {} at {}";
constexpr STRING::Hot REFUSED = "split refused: outside clip";
constexpr Whole ARITY = 5;
constexpr Integer BASE = 10;

struct Cut {
  Whole track = NONE, lane = NONE, placement = NONE, at = NONE;
};

::Cut last;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, ::BASE);
}

auto carved(const Placement &seat, Whole standing, Whole at, Edit &edit)
  -> Whole {
  const Vector<Clip> spans = TIMELINE::spans(seat.track, seat.lane);
  if (standing >= spans.size()) return NONE;
  const Clip span = spans[standing];
  if (at <= span.at || at >= span.at + span.frames) return NONE;
  const Whole kind = TIMELINE::held().tracks[seat.track].lanes[seat.lane].kind;
  const Vector<Clip> pieces = COMMANDS::SPLIT::cut(span, kind, at);
  if (!TIMELINE::lift(seat.track, seat.lane, standing)) return NONE;
  edit.gone.push_back({seat.track, seat.lane, seat.placement, span});
  for (Whole piece = 0; piece < pieces.size(); ++piece) {
    const Whole row = standing + piece;
    TIMELINE::place(
      INVENTORY::held(), seat.track, seat.lane, row, pieces[piece]);
    edit.placements.push_back({seat.track, seat.lane, row, pieces[piece]});
  }
  ::last = {seat.track, seat.lane, standing, at};
  return pieces.size();
}

void split(SHELL::Session &session) {
  const Vector<String> &given = session.arguments;
  if (given.size() < ::ARITY && ::last.track == NONE)
    return session.print(::USAGE);
  if (
    given.size() >= ::ARITY &&
    COMMANDS::split(
      ::counted(given[1]), ::counted(given[2]), ::counted(given[3]),
      ::counted(given[4])) == NONE)
    return session.print(::REFUSED);
  session.print(std::format(
    ::LINE, ::last.track, ::last.lane, ::last.placement, ::last.at));
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{::COMMAND, ::HELP, ::split}});

}  // namespace

auto SOUND::COMMANDS::split(Whole track, Whole lane, Whole placement, Whole at)
  -> Whole {
  Edit edit = {.act = ::COMMAND};
  if (::carved({track, lane, placement}, placement, at, edit) == NONE)
    return NONE;
  HISTORY::record(edit);
  return placement + 1;
}

auto SOUND::COMMANDS::split(Vector<Placement> seats, Whole at) -> Whole {
  std::ranges::sort(seats, {}, [](const Placement &one) {
    return std::tuple(one.track, one.lane, one.placement);
  });
  Edit edit = {.act = ::COMMAND};
  Whole shift = 0;
  for (Whole one = 0; one < seats.size(); ++one) {
    const Placement &seat = seats[one];
    const Placement *prior = one > 0 ? &seats[one - 1] : nullptr;
    if (prior && (prior->track != seat.track || prior->lane != seat.lane))
      shift = 0;
    const Whole pieces = ::carved(seat, seat.placement + shift, at, edit);
    if (pieces != NONE) shift += pieces - 1;
  }
  if (!edit.gone.empty()) HISTORY::record(edit);
  return edit.gone.size();
}
