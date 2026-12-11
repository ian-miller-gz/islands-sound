// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../boards.hpp"
#include "../../transport.hpp"
#include "piano.grid.hpp"
#include "piano.paper.hpp"
#include "piano.places.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace GRID = SOUND::VIEWS::ROLL::GRID;

constexpr Float HAIR = 1.0f;

struct Worn {
  Whole tier = NONE;
  Flag laid = false, scoped = false;
  GUI::Extent extent;
  auto operator==(const Worn &) const -> Bool = default;
};

VIEWS::Sided<VIEWS::Pool> pool;
VIEWS::Sided<Vector<Worn>> worn;

auto place(Integer at) -> VIEWS::ROLL::SYSTEMS::Place {
  if (at < 0) return {0, Float(at) / VIEWS::ROLL::grain(), 0.0f};
  return VIEWS::ROLL::SYSTEMS::placed(Whole(at));
}

void build(Whole count) {
  const GUI::Handle page = VIEWS::document();
  for (Whole at = count; at < ::pool().stood; ++at)
    BOARDS::drop(page, GRID::named(at));
  for (Whole at = ::pool().stood; at < count; ++at) {
    BOARDS::place(
      page, VIEWS::ROLL::board().c_str(), "panel", GRID::named(at), {},
      {::HAIR, VIEWS::ROLL::STAFF::spanned().h});
    GUI::set(page, GRID::named(at).c_str(), GUI::Depth{VIEWS::ROLL::RULED});
  }
  VIEWS::built(::pool(), count);
  ::worn().resize(count);
}

void wear(GUI::Handle page, Whole at, const Worn &now) {
  if (::worn()[at] == now) return;
  ::worn()[at] = now;
  if (now.laid && now.tier == GRID::TIER::BAR) return;
  const String id = GRID::named(at);
  GUI::set(page, id.c_str(), now.extent);
  GUI::set(page, id.c_str(), GUI::Style{GRID::dress(now.tier, now.scoped)});
}

}  // namespace

void SOUND::VIEWS::ROLL::SHED::grid() {
  if (VIEWS::reborn(::pool())) ::worn().clear();
  ::build(0);
}

void SOUND::VIEWS::ROLL::grid() {
  const GUI::Handle page = document();
  const Vector<GUI::SAC::LADDER::Mark> marks = GRID::dressed();
  if (VIEWS::reborn(::pool())) ::worn().clear();
  const Whole seats = VIEWS::sized(::pool(), marks.size(), window().w);
  if (seats != ::pool().stood || ::worn().size() != seats) ::build(seats);
  VIEWS::light(::pool(), GRID::named, marks.size());
  const Float wide = WEIGHTS::hair();
  const GUI::Extent extent = STAFF::spanned();
  const Flag laid = papered(), scoped = GRID::scoped();
  for (Whole at = 0; at < marks.size(); ++at) {
    const String id = GRID::named(at);
    const SYSTEMS::Place place = ::place(marks[at].at);
    GUI::set(page, id.c_str(), GUI::Position{place.x, place.y + extent.w});
    ::wear(page, at, {GRID::tier(marks[at]), laid, scoped, {wide, extent.h}});
  }
  PAPER::grid(marks);
}

auto SOUND::VIEWS::ROLL::GRID::pool() -> const VIEWS::Pool & {
  return ::pool();
}
