// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../boards.hpp"
#include "../../kind.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;
using VIEWS::WIRED::CELL;
using VIEWS::WIRED::WIDE;

auto labelled() -> Float { return (WIDE - CELL * HALVED - AIR) / HALVED; }

}  // namespace

void SOUND::VIEWS::WIRED::SEAT::block(
  const String &box, STRING::Hot side, GUI::NGA::Port::Side facing, Whole port,
  const Port &worn, Float x, Whole shift, Flag muted, Flag knobbed) {
  const GUI::Handle page = VIEWS::document();
  const String id = WIRED::socket(box, side, port);
  const String dress =
    muted ? String(WIRED::QUIET) : String(CARRY) + KIND::spoken(worn.kind);
  const Float down = CELL * Float(1 + shift + port);
  const Float cell = facing == GUI::NGA::Port::IN ? CELL : HALF;
  if (!muted) WIRED::fill(box, id, {x, down}, {cell, CELL}, LETTER, worn);
  BOARDS::place(page, box.c_str(), "label", id, {x, down}, {cell, CELL});
  GUI::set(page, id.c_str(), GUI::Style{dress.c_str()});
  GUI::set(page, id.c_str(), GUI::Size{LETTER});
  GUI::set(page, id.c_str(), GUI::Text{WIRED::RESTING});
  GUI::NGA::set(
    page, id.c_str(),
    GUI::NGA::Port{facing, WIRED::worded(worn).c_str(), muted});
  const Float wide = ::labelled() - (knobbed ? KNOB - AIR : 0.0f);
  const Float band = facing == GUI::NGA::Port::IN
                       ? CELL
                       : WIDE - HALF - wide - (knobbed ? KNOB : 0.0f);
  WIRED::label(box, id, {band, down}, {wide, CELL}, LETTER, worn);
}

auto SOUND::VIEWS::WIRED::SEAT::banded() -> GUI::Extent {
  return {WIDE - CELL * FACED - AIR, CELL};
}
