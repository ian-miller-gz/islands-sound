// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "lanes.internal.hpp"

namespace {

constexpr STRING::Hot STEM = "band";

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::berth(Whole row) -> String {
  return std::format("{}.{}.{}", board(), ::STEM, row);
}

void SOUND::VIEWS::ARRANGEMENT::pooled(
  Pool &pool, Whole count, const Hands &hands) {
  reborn(pool);
  for (Whole row = count; row < pool.stood; ++row) hands.drop(berth(row));
  for (Whole row = pool.stood; row < count; ++row) hands.hang(berth(row));
  built(pool, count);
}
