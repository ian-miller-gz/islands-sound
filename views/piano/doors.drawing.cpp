// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "piano.notation.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "bench presentation {}";
constexpr STRING::Hot REFUSED = "notation [grid|staff|percussion|kit]";

struct Held {
  Flag on = false;
  Whole drawing = 0;
};

VIEWS::Sided<Held> held;

auto fetched() -> Whole {
  return VIEWS::ROLL::clamp(VIEWS::ROLL::seen().drawing);
}

}  // namespace

auto SOUND::VIEWS::ROLL::pin(Flag on) -> Flag {
  const Flag stood = ::held().on;
  ::held() = {on, on ? ::fetched() : 0};
  return stood;
}

void SOUND::VIEWS::ROLL::drawn(Whole drawing) {
  faced().drawing = drawing;
  if (::held().on) pin(true);
}

auto SOUND::VIEWS::ROLL::GET::drawing() -> Whole {
  return ::held().on ? ::held().drawing : ::fetched();
}

auto SOUND::VIEWS::ROLL::GET::notation() -> Whole {
  return DRAWINGS[drawing()].notation;
}

auto SOUND::VIEWS::ROLL::GET::presentation() -> Whole {
  return DRAWINGS[drawing()].presentation;
}

auto SOUND::VIEWS::ROLL::GET::pitched() -> Flag {
  return notation() == TONAL && presentation() == PRESENTATION::STAFF;
}

auto SOUND::VIEWS::ROLL::GET::staffed() -> Flag {
  return notation() == PERCUSSION || pitched();
}

void SOUND::VIEWS::ROLL::present(SHELL::Session &session) {
  if (!GET::staffed()) return;
  session.print(std::format(::LINE, PRESENTATIONS[GET::presentation()]));
}

void SOUND::VIEWS::ROLL::draw(SHELL::Session &session) {
  if (session.arguments.size() > 1) {
    const Whole drawing = ROLL::find(session.arguments[1]);
    if (drawing == NONE) return session.print(::REFUSED);
    drawn(drawing);
  }
  notate(session);
}
