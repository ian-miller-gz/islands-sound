// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>

#include "inventory.internal.hpp"

namespace {
using std::uint64_t;

constexpr Whole SPEC = 16, PCM = 1, IEEE = 3, BYTE = 8;
constexpr Whole PAIR = 2, WIDE = 4, LONG = 8;

constexpr uint64_t ELSEWHERE = 0xffffffff;

constexpr uint64_t PLAIN = 36, WIDER = 28, STATED = PLAIN + BYTE + WIDER;

void put(Vector<Byte> &into, STRING::Hot tag) {
  into.insert(into.end(), tag, tag + WIDE);
}

void put(Vector<Byte> &into, uint64_t value, Whole width) {
  for (Whole index = 0; index < width; ++index)
    into.push_back(static_cast<Byte>((value >> (BYTE * index)) & 0xffu));
}

void widened(Vector<Byte> &into, uint64_t bytes, Whole frames) {
  ::put(into, "RF64"), ::put(into, ELSEWHERE, WIDE), ::put(into, "WAVE");
  ::put(into, "ds64"), ::put(into, WIDER, WIDE);
  ::put(into, STATED + bytes, LONG), ::put(into, bytes, LONG);
  ::put(into, frames, LONG), ::put(into, 0, WIDE);
}

}  // namespace

auto SOUND::INVENTORY::RIFF::head(
  Whole rate, Whole channels, Whole frames, Whole depth) -> Vector<Byte> {
  const Whole align = channels * depth / ::BYTE;
  const uint64_t bytes = uint64_t(frames) * align;
  const Flag wide = bytes > ELSEWHERE - PLAIN;
  Vector<Byte> into;
  if (wide)
    ::widened(into, bytes, frames);
  else
    ::put(into, "RIFF"), ::put(into, PLAIN + bytes, WIDE), ::put(into, "WAVE");
  ::put(into, "fmt "), ::put(into, SPEC, WIDE);
  ::put(into, depth == EXACT ? IEEE : PCM, PAIR);
  ::put(into, channels, PAIR), ::put(into, rate, WIDE);
  ::put(into, uint64_t(rate) * align, WIDE), ::put(into, align, PAIR);
  ::put(into, depth, PAIR);
  ::put(into, "data"), ::put(into, wide ? ELSEWHERE : bytes, WIDE);
  return into;
}
