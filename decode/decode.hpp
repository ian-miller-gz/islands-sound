// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <threads/shared.hpp>

namespace SOUND::DECODE {

constexpr Whole LONGEST = 4 * 60 * 60;
constexpr Whole SLOWEST = 1000, FASTEST = 768000;
constexpr Whole WIDEST = 2;
constexpr Whole ABSENT = static_cast<Whole>(-1);

constexpr STRING::Hot FOREIGN = "not audio", LONG = "sound too long",
                      LARGE = "audio file too large", WIDE = "too many lanes",
                      EMPTY = "no frames", UNREADABLE = "unreadable",
                      CHAINED = "not one Vorbis stream",
                      BROKEN = "audio damaged";

enum Kind : Whole { NEITHER, FLAC, MP3, VORBIS };

struct Head {
  Whole kind = NEITHER;
  Whole channels = 0, rate = 0, frames = 0;
  STRING::Hot refusal = "";
};

struct Sound {
  Vector<Vector<Float>> lanes;
  Whole rate = 0;
  Flag cut = false;
  STRING::Hot refusal = "";
};

auto kind(const Vector<Byte> &bytes) -> Whole;

auto heard(const String &path) -> Head;

using Halt = const THREADS::Shared<Flag> *;

auto read(const Vector<Byte> &bytes, Halt halt = nullptr) -> Sound;

auto named(const String &path) -> Flag;

auto fits(Whole frames, Whole rate) -> Flag;

}  // namespace SOUND::DECODE
