// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "piano.bench.hpp"

namespace {
using namespace SOUND;
namespace KEPT = SOUND::VIEWS::ROLL::KEPT;

struct Cell {
  STRING::Hot id = "";
  Float KEPT::Values::*field = nullptr;
};

constexpr Cell CELLS[] = {
  {KEPT::SNAP, &KEPT::Values::snap},
  {KEPT::LENGTH, &KEPT::Values::length},
  {KEPT::LOUD, &KEPT::Values::loud}};

struct Shown {
  VIEWS::TOOLS::Shown each[std::size(::CELLS)] = {};
};

VIEWS::Sided<KEPT::Values> held;
VIEWS::WINDOWS::Each<Shown> shown;

}  // namespace

auto SOUND::VIEWS::ROLL::KEPT::values() -> const Values & { return ::held(); }

void SOUND::VIEWS::ROLL::KEPT::sync(GUI::Handle page) {
  for (Whole at = 0; at < std::size(::CELLS); ++at)
    TOOLS::sync(
      page, ::CELLS[at].id, ::held().*::CELLS[at].field, ::shown().each[at]);
}

void SOUND::VIEWS::ROLL::KEPT::forget() {
  for (TOOLS::Shown &cell : ::shown().each) cell.known = false;
}
