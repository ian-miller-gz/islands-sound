// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <cstring>

#include "cache.hpp"

namespace {
using namespace SOUND;
using CACHE::Bits;
using CACHE::Key;

constexpr Bits HIGH = 0x9e3779b185ebca87, LOW = 0xc2b2ae3d27d4eb4f;
constexpr Key SEED = {.high = 0x165667b19e3779f9, .low = 0x27d4eb2f165667c5};
constexpr Status TURN = 31;
constexpr Whole PAIR = sizeof(Bits) / sizeof(Float);

auto stirred(Bits half, Bits fact, Bits odd) -> Bits {
  return std::rotl((half ^ fact) * odd, ::TURN);
}

auto laned(Key key, const Vector<Float> &lane) -> Key {
  const Float *from = lane.data();
  const Whole pairs = lane.size() / ::PAIR;
  for (Whole at = 0; at < pairs; ++at, from += ::PAIR) {
    Bits fact = 0;
    std::memcpy(&fact, from, sizeof(fact));
    key.high = ::stirred(key.high, fact, ::HIGH);
    key.low = ::stirred(key.low, fact, ::LOW);
  }
  if (lane.size() % ::PAIR != 0)
    key = CACHE::folded(key, std::bit_cast<std::uint32_t>(*from));
  return CACHE::folded(key, lane.size());
}

}  // namespace

auto SOUND::CACHE::folded(Key key, Bits fact) -> Key {
  return {
    .high = ::stirred(key.high, fact, ::HIGH),
    .low = ::stirred(key.low, fact, ::LOW)};
}

auto SOUND::CACHE::digest(const Samples::Held &lanes) -> Key {
  Key key = ::SEED;
  for (const Vector<Float> &lane : lanes) key = ::laned(key, lane);
  return folded(folded(key, lanes.size()), ::HIGH);
}
