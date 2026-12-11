// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "views.internal.hpp"
#include "views.split.internal.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::MAIN;

constexpr STRING::Hot DOCK = "tools.dock";
constexpr STRING::Hot LIT = "selected";
constexpr Float AIR = 8.0f;
constexpr Float FLUSH = 0.0f;
constexpr STRING::Hot ROWS[] = {
  MAIN,
  VIEWS::SPLIT::BAR,
  VIEWS::SPLIT::GROUND::UPPER,
  VIEWS::SPLIT::GROUND::LOWER,
  VIEWS::SPLIT::RIM,
  VIEWS::SPLIT::OUTLINE};
constexpr Whole COUNT = std::size(ROWS);

struct Field {
  Float margins[COUNT] = {};
  Float east = FLUSH;
  GUI::Carry carry;
  Whole born = 0;
  Flag known = false, laid = false, docked = false;
};

VIEWS::WINDOWS::Each<Field> fields;

void read(GUI::Handle page) {
  ::Field &field = ::fields();
  for (Whole row = 0; row < ::COUNT; ++row)
    field.margins[row] = GUI::GET::extent(page, ::ROWS[row]).w;
  field.east = GUI::GET::extent(page, MAIN).w;
  field.carry = GUI::GET::carry(page, VIEWS::TOOLS::HANDLE);
  field.known = true;
  field.laid = false;
}

auto column(GUI::Handle page) -> Float {
  return GUI::GET::extent(page, VIEWS::TOOLS::PALETTE).w + ::AIR;
}

void laid(GUI::Handle page) {
  ::Field &field = ::fields();
  const Float more = field.docked ? ::column(page) : ::FLUSH;
  for (Whole row = 0; row < ::COUNT; ++row) {
    const GUI::Extent size = GUI::GET::extent(page, ::ROWS[row]);
    GUI::set(page, ::ROWS[row], GUI::Extent{field.margins[row] + more, size.h});
  }
  const GUI::Carry carry = field.docked ? GUI::Carry{} : field.carry;
  GUI::set(page, VIEWS::TOOLS::HANDLE, carry);
  GUI::set(page, ::DOCK, GUI::Style{field.docked ? ::LIT : VIEWS::PLAIN});
  field.laid = true;
}

auto head(GUI::Handle page) -> GUI::Position {
  return {-::fields().east, GUI::GET::position(page, MAIN).y};
}

}  // namespace

void SOUND::VIEWS::TOOLS::dock(Flag on) {
  ::fields().docked = on;
  ::fields().laid = false;
}

void SOUND::VIEWS::TOOLS::hold(GUI::Handle page) {
  ::Field &field = ::fields();
  if (reborn(field.born) || !field.known) ::read(page);
  if (GUI::GET::clicked(page, ::DOCK)) dock(!field.docked);
  if (!field.laid) ::laid(page);
  if (!field.docked) return;
  const GUI::Position at = ::head(page);
  if (GUI::GET::position(page, HANDLE) != at) GUI::set(page, HANDLE, at);
}

auto SOUND::VIEWS::TOOLS::GET::docked() -> Flag { return ::fields().docked; }
