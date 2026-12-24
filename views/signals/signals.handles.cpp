// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Point;

constexpr STRING::Hot GRIP = "grip";
constexpr STRING::Hot DRESS = "bendhandle";
constexpr STRING::Hot STEM = "bend";
const CONSTANTS::Constant HANDLE{
  "signals.handle", "Bend handle size", 10.0f, 4.0f, 32.0f};
constexpr Float LIFT = 0.75f;

struct Seat {
  GUI::Position at;
  Flag worn = false;
};

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<::Seat>> seats;

auto bed() -> String { return VIEWS::SIGNALS::board() + "." + ::STEM; }

auto extent() -> GUI::Extent {
  const Float across = VIEWS::SIGNALS::scaled();
  const Float down = VIEWS::SIGNALS::sunk();
  return {
    across > 0.0f ? ::HANDLE / across : ::HANDLE,
    down > 0.0f ? ::HANDLE / down : ::HANDLE};
}

void build(GUI::Handle page, Whole count) {
  const String field = VIEWS::SIGNALS::board();
  BOARDS::sweep(page, ::bed().c_str(), count, ::pool().stood);
  for (Whole row = ::pool().stood; row < count; ++row) {
    const String id = VIEWS::SIGNALS::handle(row);
    BOARDS::place(page, field.c_str(), ::GRIP, id, {}, {});
    GUI::set(page, id.c_str(), GUI::Depth{::LIFT});
    GUI::set(page, id.c_str(), GUI::Axis{});
    GUI::set(page, id.c_str(), GUI::Style{::DRESS});
  }
  VIEWS::built(::pool(), count);
  ::seats().resize(count);
}

void seat(GUI::Handle page, const Vector<Point> &rows, Whole row) {
  const String id = VIEWS::SIGNALS::handle(row);
  const Flag lit = VIEWS::SIGNALS::bendable(rows, row);
  GUI::set(page, id.c_str(), GUI::Visibility{lit});
  if (!lit || row == VIEWS::SIGNALS::held()) return;
  const GUI::Position at = VIEWS::SIGNALS::middle(rows, row, ::extent());
  if (::seats()[row].worn && ::seats()[row].at == at) return;
  GUI::set(page, id.c_str(), at);
  GUI::set(page, id.c_str(), ::extent());
  ::seats()[row] = {at, true};
}

}  // namespace

void SOUND::VIEWS::SIGNALS::handles(const Vector<Point> &rows) {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::pool())) ::seats().clear();
  const Whole count = VIEWS::sized(::pool(), rows.size(), window());
  if (count != ::pool().stood) ::build(page, count);
  for (Whole row = 0; row < ::pool().stood; ++row) ::seat(page, rows, row);
}

void SOUND::VIEWS::SIGNALS::SHED::handles() {
  VIEWS::reborn(::pool());
  ::build(document(), 0);
}

auto SOUND::VIEWS::SIGNALS::handle(Whole row) -> String {
  return GUI::SAC::SEAT::named(::bed().c_str(), row);
}

auto SOUND::VIEWS::SIGNALS::handled(const String &id) -> Whole {
  return GUI::SAC::SEAT::row(id, ::bed().c_str());
}

auto SOUND::VIEWS::SIGNALS::handled() -> Whole { return ::pool().stood; }

auto SOUND::VIEWS::SIGNALS::travelled(Whole row) -> Float {
  if (row >= ::seats().size() || !::seats()[row].worn) return 0.0f;
  const String id = handle(row);
  return GUI::GET::position(document(), id.c_str()).y - ::seats()[row].at.y;
}

void SOUND::VIEWS::SIGNALS::unseat(Whole row) {
  if (row < ::seats().size()) ::seats()[row].worn = false;
}
