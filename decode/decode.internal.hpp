// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "decode.hpp"

namespace SOUND::DECODE {

struct Part {
  const Byte *bytes = nullptr;
  Whole size = 0;
  auto from(Whole at) const -> Part {
    return at < size ? Part{bytes + at, size - at} : Part{};
  }
};

auto part(const Vector<Byte> &bytes) -> Part;

auto high(const Part &part, Whole at, Whole width) -> Whole;
auto low(const Part &part, Whole at, Whole width) -> Whole;

auto tagged(const Part &part, Whole at, STRING::Hot tag) -> Flag;

auto skipped(const Part &part) -> Whole;

constexpr Whole BLOCK = 4096;
using Pull = Whole (*)(void *decoder, Float *into, Whole frames);
void pour(Sound &sound, Whole channels, Pull pull, void *decoder, Halt halt);

void closed(Sound &sound, Flag cut);

auto refusal(Whole channels, Whole rate, Whole frames) -> STRING::Hot;

auto refused(STRING::Hot why) -> Sound;

auto flac(const Part &part, Halt halt) -> Sound;
auto mp3(const Part &part, Halt halt) -> Sound;
auto vorbis(const Part &part, Halt halt) -> Sound;

struct Frame {
  Whole at = ABSENT;
  Whole length = 0, samples = 0;
  Whole rate = 0, channels = 0, bits = 0;
  auto same(const Frame &frame) const -> Flag {
    return rate == frame.rate && samples == frame.samples;
  }
};

auto framed(const Part &part, Whole at) -> Frame;

auto spotted(const Part &part) -> Frame;

auto counted(const Part &part, const Frame &first) -> Whole;

auto unbroken(const Part &part, const Frame &first) -> Flag;

struct Pages {
  Whole ends = 0, frames = 0;
  Flag closed = false, several = false;
};

auto paged(const Part &part) -> Pages;

auto closing(const Part &tail) -> Whole;

auto opening(const Part &part) -> Whole;

}  // namespace SOUND::DECODE
