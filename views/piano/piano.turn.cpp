// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "piano.handed.hpp"
#include "piano.modes.hpp"
#include "piano.rows.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

struct Stand {
  Whole drawing = NONE, made = 0, gathered = 0, mode = 0;
  Vector<Whole> chosen;
  Float zoom = 0.0f, density = 0.0f;
  Flag still = false;
  auto operator==(const Stand &) const -> Bool = default;
};

VIEWS::Sided<Stand> stands;
VIEWS::Sided<Whole> turns, grounds;
VIEWS::Sided<Whole> rowed;

auto standing() -> Stand {
  const Flag paged = ROLL::papered();
  const Flag stale = paged && SHEET::GET::sheet().stale;
  return {
    ROLL::GET::drawing(),
    paged ? SHEET::GET::sheet().made : 0,
    ROLL::GET::gathering(),
    ROLL::MODE::held(),
    ROLL::chosen(VIEWS::document()),
    ROLL::scaled(),
    ROLL::GET::density(),
    !stale && !ROLL::HANDS::handled()};
}

}  // namespace

void SOUND::VIEWS::ROLL::turned(Flag changed) {
  Stand now = ::standing();
  const Flag laned = ROWS::moved(::rowed()) && !papered();
  const Flag moved = laned || !(now == ::stands());
  if (moved) ++::grounds();
  if (moved || changed) ++::turns();
  ::stands() = std::move(now);
}

auto SOUND::VIEWS::ROLL::GET::turn() -> Whole { return ::turns(); }

auto SOUND::VIEWS::ROLL::GET::ground() -> Whole { return ::grounds(); }
