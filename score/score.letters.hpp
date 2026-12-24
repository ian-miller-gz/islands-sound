// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "score.doors.hpp"

namespace SOUND::SCORE {

struct Lettered {
  Whole first = NONE;
  Whole classes[LETTERS] = {};
};

auto lettered(const Key &named) -> Lettered;

auto bent(Whole letter, Whole pitch) -> Integer;

}  // namespace SOUND::SCORE
