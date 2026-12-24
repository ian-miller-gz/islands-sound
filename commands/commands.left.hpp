// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::COMMANDS::LEFT {

struct Offer {
  String path, session;
  Whole frames = 0;
};

auto offered() -> const Offer *;

void answer(Flag take);

auto wanted() -> String;
void waive();

void tend();

}  // namespace SOUND::COMMANDS::LEFT
