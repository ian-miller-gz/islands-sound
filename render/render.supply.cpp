// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../inventory.hpp"
#include "render.internal.hpp"

namespace {
Whole seen = 0;
}  // namespace

void SOUND::RENDER::supply() {
  const Whole now = INVENTORY::counted();
  if (std::exchange(::seen, now) != now) GRAPH::supplied();
}
