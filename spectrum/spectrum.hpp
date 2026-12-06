// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../arrangement.hpp"

namespace SOUND::SPECTRUM {

constexpr Whole SIZES[] = {512, 1024, 2048, 4096, 8192};
constexpr Whole SIZE = 2048;
constexpr Whole OVERLAP = 4;
enum : Whole { LINEAR, LOG, MEL };
constexpr STRING::Hot SCALES[] = {"linear", "log", "mel"};
constexpr Whole SCALE = LOG;
constexpr Float GAIN = 20.0f, RANGE = 80.0f;
constexpr Float LOW = 20.0f;
constexpr Whole STEPS = 10;

struct Settings {
  Whole size = SIZE, scale = SCALE;
  Float gain = GAIN, range = RANGE;
};

struct Picture {
  Whole hop = 0, bands = 0;
  Vector<Float> levels;
  Flag ready = false;
};

auto picture(const Vector<Float> &folded, const Settings &settings, Whole bands)
  -> Picture;

auto step(const Settings &settings, Float decibels) -> Whole;

auto centre(const Settings &settings, Whole bands, Whole band) -> Float;

auto band(const Settings &settings, Whole bands, Float hz) -> Float;

void open();

void close();

namespace GET {

auto picture(
  Whole stock, const ARRANGEMENT::TRACK::LANE::Clip &clip,
  const Settings &settings, Whole bands) -> const Picture &;

}  // namespace GET

}  // namespace SOUND::SPECTRUM
