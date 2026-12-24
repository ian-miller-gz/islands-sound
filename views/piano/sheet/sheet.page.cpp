// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.page.hpp"

#include <island/gui/nga.hpp>

#include "sheet.ink.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;
using SHEET::SLOT::Slot;

constexpr Whole BESIDE = 1;

constexpr Whole STRAYS = 99;

VIEWS::Sided<Vector<Slot>> slots;
VIEWS::Sided<Slot> loose;
VIEWS::Sided<Whole> born;

struct Range {
  Whole first = 0, last = 0;
};

void fresh() {
  if (!VIEWS::reborn(::born())) return;
  ::slots().clear();
  ::loose() = {};
}

auto seen() -> Range {
  const Float down =
    GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str()).y;
  const Whole first = SYSTEMS::GET::held(down);
  const Whole last = SYSTEMS::GET::held(down + ROLL::window().h);
  const Whole rows = SHEET::GET::sheet().rows.size();
  return {
    first < ::BESIDE ? 0 : first - ::BESIDE,
    std::min(last + ::BESIDE + 1, rows)};
}

void seated(Whole row, const SHEET::Worn &worn) {
  const SHEET::Sheet &sheet = SHEET::GET::sheet();
  const Whole at = row % ::slots().size();
  Slot &slot = ::slots()[at];
  const Flag stands = slot.row == row && slot.made == sheet.made;
  if (stands && slot.worn == worn) return;
  if (!stands) slot.page = INK::drawn(sheet, row);
  slot.row = row;
  slot.made = sheet.made;
  slot.worn = worn;
  SHEET::SLOT::lay(at, slot, SHEET::dressed(slot.page, worn));
}

void emptied(const Range &range) {
  for (Whole at = 0; at < ::slots().size(); ++at) {
    Slot &slot = ::slots()[at];
    if (slot.row == NONE) continue;
    if (slot.row >= range.first && slot.row < range.last) continue;
    if (slot.made == SHEET::GET::sheet().made) continue;
    slot.row = NONE;
    SHEET::SLOT::lay(at, slot, {});
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::paged() {
  ::fresh();
  if (!papered()) return SHED::page();
  const ::Range range = ::seen();
  const Whole wanted = range.last - range.first;
  if (wanted > ::slots().size()) {
    SHED::page();
    ::slots().resize(wanted);
  }
  ::emptied(range);
  const Worn now = worn();
  for (Whole row = range.first; row < range.last; ++row) ::seated(row, now);
  SLOT::lay(::STRAYS, ::loose(), strays());
}

void SOUND::VIEWS::ROLL::SHEET::SHED::page() {
  ::fresh();
  SLOT::drop(::STRAYS, ::loose());
  for (Whole at = 0; at < ::slots().size(); ++at) SLOT::drop(at, ::slots()[at]);
  ::slots().clear();
}
