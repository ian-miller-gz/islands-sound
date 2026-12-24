// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.quantize.hpp"

namespace {
using namespace SOUND;

VIEWS::GRID::Reader reader = nullptr;

}  // namespace

auto SOUND::VIEWS::GRID::state(Reader reader) -> Flag {
  ::reader = reader;
  return true;
}

auto SOUND::VIEWS::GET::grid() -> COMMANDS::Grid {
  return ::reader == nullptr ? COMMANDS::Grid{} : ::reader();
}

void SOUND::VIEWS::quantized(
  Whole track, Whole lane, Whole placement, Float sense) {
  COMMANDS::AWAIT::quantize({track, lane, placement}, GET::grid(), sense);
}
