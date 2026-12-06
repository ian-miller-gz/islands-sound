// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../shape.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NODE = "node";
constexpr STRING::Hot SAID = "signals chosen {}";
constexpr STRING::Hot ROW = " {}";

VIEWS::Sided<Vector<VIEWS::SIGNALS::Point>> laid;
VIEWS::Sided<VIEWS::Pool> pool;

auto seat(Whole row) -> String {
  return GUI::SAC::SEAT::named(VIEWS::SIGNALS::board().c_str(), row);
}

void build(GUI::Handle page, const String &field, Whole count) {
  BOARDS::sweep(page, field.c_str(), count, ::pool().stood);
  for (Whole row = ::pool().stood; row < count; ++row) {
    const String id = ::seat(row);
    BOARDS::place(page, field.c_str(), ::NODE, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::SIGNALS::SEATED});
  }
  VIEWS::built(::pool(), count);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::wide() -> Float {
  const Float scale = scaled();
  return scale > 0.0f ? PLATE / scale : PLATE;
}

auto SOUND::VIEWS::SIGNALS::deep() -> Float {
  const Float scale = sunk();
  return scale > 0.0f ? PLATE / scale : PLATE;
}

void SOUND::VIEWS::SIGNALS::plates() {
  const GUI::Handle page = document();
  const String field = board();
  if (VIEWS::reborn(::pool())) ::laid().clear();
  Vector<Point> wanted = folded(points(), scaled());
  steadied(wanted);
  const Whole seats = VIEWS::sized(::pool(), wanted.size(), window());
  if (seats != ::pool().stood) ::build(page, field, seats);
  VIEWS::light(::pool(), ::seat, wanted.size());
  followed(page, wanted);
  ::laid() = wanted;
  placed(page);
  readout();
  segments();
}

void SOUND::VIEWS::SIGNALS::SHED::plates() {
  VIEWS::reborn(::pool());
  ::build(document(), board(), 0);
  ::laid().clear();
}

auto SOUND::VIEWS::SIGNALS::plated() -> Whole { return ::pool().stood; }

auto SOUND::VIEWS::SIGNALS::shown() -> const Vector<Point> & {
  return ::laid();
}

void SOUND::VIEWS::SIGNALS::plates(SHELL::Session &session) {
  readout(session);
  for (Whole row = 0; row < ::laid().size(); ++row)
    session.print(std::format(
      "plate {} stock {} index {} at {} value {:g} until {} shape {}", row,
      ::laid()[row].stock, ::laid()[row].index, ::laid()[row].at,
      ::laid()[row].value, ::laid()[row].until,
      SHAPE::spoken(::laid()[row].shape)));
  const Vector<Whole> rows = chosen();
  String said = std::format(::SAID, rows.size());
  for (const Whole row : rows) said += std::format(::ROW, row);
  session.print(said);
  segments(session);
}
