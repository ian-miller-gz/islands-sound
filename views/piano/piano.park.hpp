// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::ROLL {

void owe();

void rest();

void bound();

struct Sight {
  Float from = 0.0f, to = 0.0f;
};
auto sight() -> Sight;

void park();
void settle();

}  // namespace SOUND::VIEWS::ROLL
