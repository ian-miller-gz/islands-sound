// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"
#include "../stock.hpp"
#include "../timeline.hpp"

namespace SOUND::COMMANDS::EXPORTS {

enum Range : Whole { SONG, LOOP, CLIPS };

enum Tail : Whole { AUTOMATIC, RINGING, CUT };

constexpr Whole SIXTEEN = 16, DEEP = 24, EXACT = 32;

struct Form {
  Whole range = SONG, depth = SIXTEEN, rate = RATE, tail = AUTOMATIC;
  Vector<TIMELINE::Placed> clips;
};

auto spanned(const Form &form) -> Span;

auto bounded(const Form &form) -> Flag;

}  // namespace SOUND::COMMANDS::EXPORTS
