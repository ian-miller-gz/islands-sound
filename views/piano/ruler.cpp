// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/ladder.hpp>

#include "../views.ruler.hpp"
#include "piano.bench.hpp"
#include "piano.ruler.hpp"
#include "piano.tape.hpp"

namespace {
using namespace SOUND;
namespace RULER = SOUND::VIEWS::ROLL::RULER;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr STRING::Hot CELL = "entry", OVERLAID = "pagecell", TIP = "ruler";
constexpr STRING::Hot INK = "rulerink";

void lettered(GUI::Handle page, const String &id) {
  const String label = RULER::cell(id, RULER::LABELED);
  RULER::place(
    page, id, "label", label, {VIEWS::RULER::INSET, VIEWS::RULER::PAD},
    {RULER::CROWD, VIEWS::RULER::LETTER});
  GUI::set(page, label.c_str(), GUI::Style{::INK});
  GUI::set(page, label.c_str(), GUI::Size{VIEWS::RULER::LETTER});
}

void build(RULER::Seat &seat, Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < seat.ticks.stood; ++at)
    GUI::NODES::remove(page, RULER::tick(seat.id, at).c_str());
  for (Whole at = seat.ticks.stood; at < count; ++at) {
    const String id = RULER::tick(seat.id, at);
    RULER::place(page, seat.id, "button", id, {}, {});
    GUI::set(
      page, id.c_str(),
      GUI::Style{seat.id == VIEWS::ROLL::strip() ? ::CELL : ::OVERLAID});
    VIEWS::TOOLTIPS::note(page, id, ::TIP);
    const String mark = RULER::cell(id, RULER::MARKED);
    RULER::place(page, id, "panel", mark, {}, {});
    GUI::set(page, mark.c_str(), GUI::Style{::INK});
    ::lettered(page, id);
  }
  VIEWS::built(seat.ticks, count);
}

void lit(RULER::Seat &seat, Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < seat.ticks.stood; ++at)
    GUI::set(page, RULER::tick(seat.id, at).c_str(), GUI::Visibility{false});
  for (Whole at = seat.ticks.lit; at < count; ++at)
    GUI::set(page, RULER::tick(seat.id, at).c_str(), GUI::Visibility{true});
  seat.ticks.lit = count;
}

void ruled(const RULER::Band &band, const GUI::SAC::LADDER::Rung &step) {
  const Vector<GUI::SAC::LADDER::Mark> dressed = RULER::marks(band);
  RULER::Seat &seat = RULER::seat(band.id);
  if (VIEWS::reborn(seat.ticks)) seat.capped = false;
  const Whole seats =
    VIEWS::sized(seat.ticks, dressed.size(), VIEWS::ROLL::window().w);
  if (seats != seat.ticks.stood) ::build(seat, seats);
  ::lit(seat, dressed.size());
  RULER::dress(band, step, dressed);
  RULER::located(band, dressed);
  if (!SYSTEMS::GET::wrapped()) RULER::capped(band);
  RULER::cells(band, step, dressed);
}

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::tick(const String &band, Whole at) -> String {
  return std::format("{}.{}", band, at);
}

auto SOUND::VIEWS::ROLL::RULER::cell(const String &id, STRING::Hot part)
  -> String {
  return id + "." + part;
}

void SOUND::VIEWS::ROLL::RULER::place(
  GUI::Handle page, const String &parent, STRING::Hot kind, const String &id,
  GUI::Position at, GUI::Extent size) {
  GUI::NODES::create(page, parent.c_str(), kind, id.c_str());
  GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), size);
}

void SOUND::VIEWS::ROLL::SHED::ruler() {
  for (RULER::Seat &seat : RULER::seats())
    if (VIEWS::reborn(seat.ticks))
      seat.capped = false;
    else
      ::build(seat, 0);
}

void SOUND::VIEWS::ROLL::ruler() {
  RULER::shown(SYSTEMS::GET::wrapped());
  const Vector<RULER::Band> bands = RULER::bands();
  RULER::lay(bands);
  const GUI::SAC::LADDER::Rung step = RULER::rung();
  for (const RULER::Band &band : bands) ::ruled(band, step);
  RULER::cycle(bands, step);
}
