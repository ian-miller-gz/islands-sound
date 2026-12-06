// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <numbers>

#include "../stock.hpp"
#include "spectrum.hpp"

namespace SOUND::SPECTRUM {

constexpr Float HALF = 0.5f;
constexpr Whole RADIX = 2;
constexpr Float TAU = std::numbers::pi_v<Float> * Float(RADIX);

struct Share {
  Whole bin = 0;
  Float width = 0.0f;
};

struct Band {
  Vector<Share> shares;
  Float width = 0.0f;
};

struct Wave {
  Vector<Float> real, imag;
};

struct Job {
  Vector<Float> folded;
  Settings settings;
  Whole bands = 0;
};

auto turns(Whole size) -> Wave;

void transform(Wave &wave, const Wave &turned);

auto reach(const Settings &settings, Float along) -> Float;

auto folded(const Take &take) -> Vector<Float>;

auto table(const Settings &settings, Whole bands, Whole size) -> Vector<Band>;

auto power(const Band &band, const Vector<Float> &powers) -> Float;

namespace DESK {

auto idle() -> Flag;

auto take() -> Picture;

void post(Job &&job);

}  // namespace DESK

}  // namespace SOUND::SPECTRUM
