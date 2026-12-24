// SPDX-License-Identifier: AGPL-3.0-or-later
#include "decode.internal.hpp"

namespace {
using namespace SOUND;
using DECODE::Frame;
using DECODE::Part;

constexpr Whole RATES[] = {44100, 48000, 32000, 0};
constexpr Whole FIRST[] = {0,   32,  40,  48,  56,  64,  80,  96,
                           112, 128, 160, 192, 224, 256, 320, 0};
constexpr Whole SECOND[] = {0,  8,  16, 24,  32,  40,  48,  56,
                            64, 80, 96, 112, 128, 144, 160, 0};
constexpr Whole HEAD = 4, SYNC = 0x7ff, THIRD = 1, ALONE = 3, NEWEST = 3;
constexpr Whole KILO = 1000, BITS = 8, SAMPLES = 1152;
constexpr Whole JUNK = 65536;
constexpr STRING::Hot COUNTS[] = {"Xing", "Info"};
constexpr STRING::Hot TAILS[] = {"TAG", "APETAGEX", "LYRICSBEGIN", "ID3"};

auto field(Whole head, Whole low, Whole width) -> Whole {
  return head >> low & ((Whole(1) << width) - 1);
}

auto trailing(const Part &part, Whole at) -> Flag {
  if (at >= part.size) return true;
  for (const STRING::Hot tail : ::TAILS)
    if (DECODE::tagged(part, at, tail)) return true;
  for (; at < part.size; ++at)
    if (part.bytes[at] != 0) return false;
  return true;
}

}  // namespace

auto SOUND::DECODE::framed(const Part &part, Whole at) -> Frame {
  if (at + ::HEAD > part.size) return {};
  const Whole head = high(part, at, ::HEAD);
  const Whole version = ::field(head, 19, 2), rate = ::field(head, 10, 2);
  if (::field(head, 21, 11) != ::SYNC || ::field(head, 17, 2) != ::THIRD)
    return {};
  const Flag newest = version == ::NEWEST;
  const Whole pace = ::field(head, 12, 4);
  const Whole bits = (newest ? ::FIRST[pace] : ::SECOND[pace]) * ::KILO;
  if (version == 1 || ::RATES[rate] == 0 || bits == 0) return {};
  const Whole halves = newest ? 0 : version == 2 ? 1 : 2;
  Frame frame = {.at = at, .bits = bits};
  frame.rate = ::RATES[rate] >> halves;
  frame.samples = newest ? ::SAMPLES : ::SAMPLES / 2;
  frame.channels = ::field(head, 6, 2) == ::ALONE ? 1 : WIDEST;
  frame.length =
    frame.samples / ::BITS * bits / frame.rate + ::field(head, 9, 1);
  return frame;
}

auto SOUND::DECODE::spotted(const Part &part) -> Frame {
  for (Whole at = 0; at < ::JUNK && at + ::HEAD <= part.size; ++at) {
    const Frame frame = framed(part, at);
    if (frame.at == ABSENT) continue;
    const Whole next = at + frame.length;
    if (next == part.size) return frame;
    const Frame behind = framed(part, next);
    if (behind.at != ABSENT && behind.same(frame)) return frame;
  }
  return {};
}

auto SOUND::DECODE::counted(const Part &part, const Frame &first) -> Whole {
  const Flag newest = first.samples == ::SAMPLES, one = first.channels == 1;
  const Whole aside = newest ? (one ? 17 : 32) : (one ? 9 : 17);
  const Whole at = first.at + ::HEAD + aside;
  for (const STRING::Hot tag : ::COUNTS)
    if (tagged(part, at, tag) && (high(part, at + ::HEAD, ::HEAD) & 1) != 0)
      return high(part, at + ::HEAD + ::HEAD, ::HEAD);
  return 0;
}

auto SOUND::DECODE::unbroken(const Part &part, const Frame &first) -> Flag {
  Whole at = first.at, frames = 0;
  while (at < part.size) {
    const Frame frame = framed(part, at);
    if (frame.at == ABSENT || !frame.same(first)) break;
    at += frame.length;
    ++frames;
  }
  const Flag ends = at <= part.size && ::trailing(part, at);
  return ends && frames >= counted(part, first);
}
