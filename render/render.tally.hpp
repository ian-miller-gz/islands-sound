// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/plugin.hpp>

#include "../score.hpp"

namespace SOUND::RENDER {

struct Tally {
  static constexpr Whole ROWS = AUDIO::PLUGIN::Event::CHANNELS + 1;
  Whole counts[ROWS] = {};
  Float loudest[ROWS] = {};
};

namespace TALLY {

void clear();

}  // namespace TALLY

namespace GET {

auto tally(const String &node) -> Tally;

}  // namespace GET

}  // namespace SOUND::RENDER
