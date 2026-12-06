// SPDX-License-Identifier: AGPL-3.0-or-later
#include "wave.internal.hpp"

auto SOUND::VIEWS::WAVE::board() -> String {
  return String(NAME) + "." + BOARD;
}

auto SOUND::VIEWS::WAVE::strip() -> String {
  return String(NAME) + "." + RULER;
}
