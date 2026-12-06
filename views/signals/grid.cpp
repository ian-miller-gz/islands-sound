// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/ladder.hpp>
#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../transport.hpp"
#include "signals.grid.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "grid";
constexpr STRING::Hot PANEL = "panel";

VIEWS::Sided<VIEWS::Pool> pool;

auto mark(Whole at) -> String {
  return std::format("{}.{}.{}", VIEWS::SIGNALS::board(), ::STEM, at);
}

auto span() -> Whole {
  return VIEWS::WARP::stepped(VIEWS::SIGNALS::axis(VIEWS::SIGNALS::GRID::CROWD));
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < ::pool().stood; ++at)
    BOARDS::drop(page, ::mark(at));
  for (Whole at = ::pool().stood; at < count; ++at) {
    BOARDS::place(
      page, VIEWS::SIGNALS::board().c_str(), ::PANEL, ::mark(at), {},
      {VIEWS::SIGNALS::HAIR, VIEWS::SIGNALS::DEEP});
    GUI::set(page, ::mark(at).c_str(), GUI::Depth{VIEWS::SIGNALS::RULED});
  }
  VIEWS::built(::pool(), count);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::beat() -> Whole {
  return SCORE::framed(PULSES, TRANSPORT::held().tempos);
}

auto SOUND::VIEWS::SIGNALS::opening() -> TRANSPORT::Section {
  const Float pan = axis(GRID::CROWD).pan;
  return VIEWS::standing(
    TRANSPORT::sections(), pan <= 0.0f ? 0 : TRANSPORT::pulsed(Whole(pan)));
}

auto SOUND::VIEWS::SIGNALS::bar() -> Whole {
  const Float pan = axis(GRID::CROWD).pan;
  const SOUND::Span bar = WARP::barred(pan <= 0.0f ? 0 : Whole(pan));
  return bar.to - bar.from;
}

void SOUND::VIEWS::SIGNALS::SHED::grid() {
  VIEWS::reborn(::pool());
  ::build(0);
}

void SOUND::VIEWS::SIGNALS::grid() {
  const GUI::Handle page = document();
  const Vector<GUI::SAC::LADDER::Mark> marks = GRID::dressed();
  VIEWS::reborn(::pool());
  const Whole seats = VIEWS::sized(::pool(), marks.size(), window());
  if (seats != ::pool().stood) ::build(seats);
  VIEWS::light(::pool(), ::mark, marks.size());
  for (Whole at = 0; at < marks.size(); ++at) {
    const String id = ::mark(at);
    GUI::set(
      page, id.c_str(), GUI::Position{across(Whole(marks[at].at)), NORTH});
    GUI::set(page, id.c_str(), GUI::Style{GRID::dress(marks[at].opens)});
  }
}

void SOUND::VIEWS::SIGNALS::grid(SHELL::Session &session) {
  const Whole step = ::span();
  const Vector<GUI::SAC::LADDER::Mark> marks = GRID::dressed();
  const TRANSPORT::Section one = opening();
  session.print(std::format(
    "grid marks {} beat {} step {} bar {} first {} metre {}/{}", ::pool().lit,
    beat(), step, one.numerator,
    marks.empty() || step == 0 ? 0 : Whole(marks.front().at) / step,
    one.numerator, one.denominator));
}
