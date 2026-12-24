// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "../stock.hpp"

namespace SOUND::CACHE {

using Bits = std::uint64_t;

struct Key {
  Bits high = 0, low = 0;
  auto operator==(const Key &other) const -> bool = default;
};

auto digest(const Samples::Held &lanes) -> Key;

auto folded(Key key, Bits fact) -> Key;

void limit(Bits bytes);

auto read(const Key &key, Samples &into) -> Flag;

void keep(const Key &key, const Samples &lanes);

void clear();

void survey();

void tend();

void close();

namespace GET {

auto limit() -> Bits;

auto used() -> Bits;
auto files() -> Whole;

auto read() -> Whole;
auto written() -> Whole;

auto busy() -> Flag;

}  // namespace GET

}  // namespace SOUND::CACHE
