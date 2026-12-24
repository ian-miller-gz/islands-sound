// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <cstdint>

#include "decode.internal.hpp"

namespace {
using namespace SOUND;
using DECODE::Part;

constexpr STRING::Hot PAGE = "OggS", VORBIS = "\x01vorbis";
constexpr Whole MARKS = 5, PLACE = 6, SERIAL = 14, CHECK = 22, COUNT = 26;
constexpr Whole LEAD = 27, WIDE = 4;
constexpr Whole OPENS = 2, CLOSES = 4;
constexpr Whole OCTETS = 256, BITS = 8, TOP = 24;
constexpr uint32_t DIVISOR = 0x04c11db7u, HIGHEST = 0x80000000u;
constexpr Whole NOWHERE = ~std::uint64_t(0) >> 1;

constexpr auto TABLE = [] {
  std::array<uint32_t, ::OCTETS> table{};
  for (Whole octet = 0; octet < ::OCTETS; ++octet) {
    uint32_t rest = static_cast<uint32_t>(octet) << ::TOP;
    for (Whole bit = 0; bit < ::BITS; ++bit)
      rest = (rest & ::HIGHEST) != 0 ? rest << 1 ^ ::DIVISOR : rest << 1;
    table[octet] = rest;
  }
  return table;
}();

auto summed(const Part &part, Whole at, Whole size) -> uint32_t {
  uint32_t rest = 0;
  for (Whole index = 0; index < size; ++index) {
    const Flag field = index >= ::CHECK && index < ::CHECK + ::WIDE;
    const auto octet =
      field ? 0u : static_cast<unsigned char>(part.bytes[at + index]);
    rest = rest << ::BITS ^ ::TABLE[rest >> ::TOP ^ octet];
  }
  return rest;
}

auto sized(const Part &part, Whole at) -> Whole {
  if (!DECODE::tagged(part, at, ::PAGE) || at + ::LEAD > part.size) return 0;
  const Whole rows = DECODE::low(part, at + ::COUNT, 1);
  Whole size = ::LEAD + rows;
  for (Whole row = 0; row < rows; ++row)
    size += DECODE::low(part, at + ::LEAD + row, 1);
  return size;
}

auto placed(const Part &part, Whole at, Whole before) -> Whole {
  const std::uint64_t place =
    std::uint64_t(DECODE::low(part, at + ::PLACE, ::WIDE)) |
    std::uint64_t(DECODE::low(part, at + ::PLACE + ::WIDE, ::WIDE)) << 32;
  return place > ::NOWHERE ? before : Whole(place);
}

}  // namespace

auto SOUND::DECODE::paged(const Part &part) -> Pages {
  Pages pages;
  const Whole serial = low(part, ::SERIAL, ::WIDE);
  for (Whole at = 0; at < part.size;) {
    const Whole size = ::sized(part, at);
    if (size == 0 || at + size > part.size) break;
    if (::summed(part, at, size) != low(part, at + ::CHECK, ::WIDE)) break;
    pages.several |= low(part, at + ::SERIAL, ::WIDE) != serial;
    pages.closed = (low(part, at + ::MARKS, 1) & ::CLOSES) != 0;
    pages.frames = ::placed(part, at, pages.frames);
    pages.ends = at += size;
  }
  return pages;
}

auto SOUND::DECODE::closing(const Part &tail) -> Whole {
  Whole frames = 0;
  for (Whole at = 0; at + ::LEAD <= tail.size; ++at)
    if (tagged(tail, at, ::PAGE)) frames = ::placed(tail, at, frames);
  return frames;
}

auto SOUND::DECODE::opening(const Part &part) -> Whole {
  const Whole at = ::LEAD + low(part, ::COUNT, 1);
  const Flag opens = (low(part, ::MARKS, 1) & ::OPENS) != 0;
  return opens && tagged(part, at, ::VORBIS) ? at : ABSENT;
}
