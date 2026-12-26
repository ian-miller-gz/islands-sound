// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"

namespace SOUND::RENDER {

template <typename Row, typename Same>
auto lift(const Row *rows, Whole size, const Same &same) -> Whole {
  Whole ends = NONE;
  Flag struck = false;
  for (Whole at = 0; at < size; ++at) {
    if (!same(rows[at])) continue;
    const Flag strikes = rows[at].edge.kind == AUDIO::PLUGIN::Event::NOTE_ON;
    if (strikes) ends = NONE;
    if (!strikes && struck && ends == NONE) ends = at;
    struck = struck || strikes;
  }
  return ends;
}

constexpr auto tapped(Whole at, Whole lift, Whole frames) -> Whole {
  return at < lift || frames == 0 ? 0 : frames - 1;
}

}  // namespace SOUND::RENDER
