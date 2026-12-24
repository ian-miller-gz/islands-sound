// SPDX-License-Identifier: AGPL-3.0-or-later
#include "decode.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole BITS = 8;
constexpr STRING::Hot TAG = "ID3";
constexpr Whole MARKS = 5, SIZE = 6, SIZES = 4, LEAD = 10;
constexpr Whole SEVEN = 7, LOW = 0x7f, FOOTED = 0x10;

auto octet(const DECODE::Part &part, Whole at) -> Whole {
  return at < part.size ? static_cast<unsigned char>(part.bytes[at]) : 0;
}

auto labelled(const DECODE::Part &part) -> Whole {
  if (!DECODE::tagged(part, 0, ::TAG) || part.size < ::LEAD) return 0;
  Whole size = 0;
  for (Whole index = 0; index < ::SIZES; ++index)
    size = size << ::SEVEN | (::octet(part, ::SIZE + index) & ::LOW);
  const Flag footed = (::octet(part, ::MARKS) & ::FOOTED) != 0;
  return ::LEAD + size + (footed ? ::LEAD : 0);
}

}  // namespace

auto SOUND::DECODE::part(const Vector<Byte> &bytes) -> Part {
  return {bytes.data(), bytes.size()};
}

auto SOUND::DECODE::high(const Part &part, Whole at, Whole width) -> Whole {
  Whole value = 0;
  for (Whole index = 0; index < width; ++index)
    value = value << ::BITS | ::octet(part, at + index);
  return value;
}

auto SOUND::DECODE::low(const Part &part, Whole at, Whole width) -> Whole {
  Whole value = 0;
  for (Whole index = width; index-- > 0;)
    value = value << ::BITS | ::octet(part, at + index);
  return value;
}

auto SOUND::DECODE::tagged(const Part &part, Whole at, STRING::Hot tag)
  -> Flag {
  for (; *tag != '\0'; ++tag, ++at)
    if (at >= part.size || part.bytes[at] != *tag) return false;
  return true;
}

auto SOUND::DECODE::skipped(const Part &part) -> Whole {
  Whole at = 0;
  while (const Whole length = ::labelled(part.from(at))) at += length;
  return at;
}
