// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "views.keys.hpp"

namespace {

Flag lettering = false, leaping = false;

}  // namespace

void SOUND::VIEWS::lettering() { ::lettering = true; }

auto SOUND::VIEWS::lettered() -> Flag {
  return std::exchange(::lettering, false);
}

auto SOUND::VIEWS::spelling() -> Flag { return ::lettering; }

void SOUND::VIEWS::leaping() { ::leaping = true; }

auto SOUND::VIEWS::leapt() -> Flag { return std::exchange(::leaping, false); }
