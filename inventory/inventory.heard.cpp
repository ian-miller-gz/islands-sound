// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../decode.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
using INVENTORY::RIFF::Shape;

constexpr Whole PCM = 1;
constexpr Whole IEEE = 3;
constexpr Whole WIDTH = 2;
constexpr Whole DEEP = 3;
constexpr Whole EXACT = 4;
constexpr Whole WIDEST = 2;

struct Refusal {
  Flag (*fails)(const Shape &shape);
  STRING::Hot word;
};

constexpr Refusal REFUSALS[] = {
  {[](const Shape &shape) -> Flag {
     const Flag pulses =
       shape.format == PCM && (shape.width == WIDTH || shape.width == DEEP);
     return !pulses && !(shape.format == IEEE && shape.width == EXACT);
   },
   "sample format unsupported"},
  {[](const Shape &shape) -> Flag {
     return shape.channels == 0 || shape.channels > WIDEST;
   },
   "too many lanes"},
  {[](const Shape &shape) -> Flag {
     return shape.size < shape.channels * shape.width;
   },
   "no frames"},
  {[](const Shape &shape) -> Flag {
     return shape.rate < DECODE::SLOWEST || shape.rate > DECODE::FASTEST;
   },
   "sample format unsupported"},
  {[](const Shape &shape) -> Flag {
     const Whole frames = shape.size / (shape.channels * shape.width);
     return shape.rate < RATE && !DECODE::fits(frames, shape.rate);
   },
   DECODE::LONG}};

}  // namespace

auto SOUND::INVENTORY::refused(std::istream &file, RIFF::Shape &shape)
  -> STRING::Hot {
  if (!RIFF::survey(file, shape)) return DECODE::BROKEN;
  for (const ::Refusal &refusal : ::REFUSALS)
    if (refusal.fails(shape)) return refusal.word;
  return "";
}

auto SOUND::INVENTORY::heard(const String &path) -> Heard {
  IO::STREAMS::Input file(path, std::ios::binary);
  if (!file) return {.refusal = UNREADABLE};
  if (!RIFF::told(file)) {
    const DECODE::Head head = DECODE::heard(path);
    return {head.channels, head.rate,   head.frames,
            head.refusal,  head.frames, true};
  }
  RIFF::Shape shape;
  const STRING::Hot why = refused(file, shape);
  if (why[0] != '\0') return {.refusal = why};
  return {
    .channels = shape.channels,
    .rate = shape.rate,
    .frames = Whole(shape.declared / (shape.channels * shape.width)),
    .stands = Whole(shape.size / (shape.channels * shape.width))};
}
