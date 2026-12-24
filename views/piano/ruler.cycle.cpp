// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "../views.cycle.hpp"
#include "piano.bench.hpp"
#include "piano.ruler.hpp"
#include "piano.tape.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;

constexpr STRING::Hot CELL = "entry", OVERLAID = "pagecell";
constexpr Float OVER = 1.0f;

auto cell(const String &band, Whole at) -> String {
  return std::format("{}.{}.{}", band, VIEWS::CYCLE, at);
}

auto down() -> Float {
  return GUI::GET::measured(VIEWS::document(), VIEWS::ROLL::strip().c_str()).h -
         VIEWS::BAND;
}

void build(RULER::Seat &seat, Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < seat.cells; ++at)
    GUI::NODES::remove(page, ::cell(seat.id, at).c_str());
  for (Whole at = seat.cells; at < count; ++at) {
    const String id = ::cell(seat.id, at);
    GUI::NODES::create(page, seat.id.c_str(), "button", id.c_str());
    GUI::set(
      page, id.c_str(),
      GUI::Style{seat.id == VIEWS::ROLL::strip() ? ::CELL : ::OVERLAID});
    GUI::set(page, id.c_str(), GUI::Depth{::OVER});
  }
  seat.cells = count;
}

void pressed(Integer at, Whole span) {
  const Integer end = at + Integer(span);
  if (end <= 0) return;
  const Vector<Tempo> &tempos = TRANSPORT::held().tempos;
  const Whole head = SCORE::framed(at < 0 ? 0 : Whole(at), tempos);
  VIEWS::cycled(Integer(head), SCORE::framed(Whole(end), tempos) - head);
}

auto pulsed(Whole pulses) -> Whole { return pulses; }

}  // namespace

void SOUND::VIEWS::ROLL::RULER::cells(
  const Band &band, const GUI::SAC::LADDER::Rung &step,
  const Vector<GUI::SAC::LADDER::Mark> &dressed) {
  const GUI::Handle page = VIEWS::document();
  Seat &seat = RULER::seat(band.id);
  if (VIEWS::reborn(seat.born)) seat.cells = 0;
  if (dressed.size() != seat.cells) ::build(seat, dressed.size());
  const Float north = ::down();
  for (Whole at = 0; at < seat.cells; ++at) {
    const String id = ::cell(band.id, at);
    const Whole span = VIEWS::spanned(dressed, at, step.span);
    GUI::set(
      page, id.c_str(), GUI::Position{RULER::at(band, dressed[at].at), north});
    GUI::set(
      page, id.c_str(),
      GUI::Extent{wide(dressed[at].at, span) * scaled(), VIEWS::BAND});
    if (GUI::GET::clicked(page, id.c_str())) ::pressed(dressed[at].at, span);
  }
}

void SOUND::VIEWS::ROLL::RULER::asked(
  const Band &band, const GUI::SAC::LADDER::Rung &step) {
  if (MODE::editing() && !papered())
    VIEWS::asked(
      band.id, marks(band), step.span, ::pulsed, VIEWS::OFFER::ARRANGEMENT);
  VIEWS::CHANGES::lay(tape(band));
}

void SOUND::VIEWS::ROLL::SHED::cycle() {
  for (RULER::Seat &seat : RULER::seats()) {
    if (VIEWS::reborn(seat.born)) seat.cells = 0;
    ::build(seat, 0);
  }
}
