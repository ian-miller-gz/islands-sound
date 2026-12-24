// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../plugin.hpp"

namespace SOUND::STAGE {

constexpr Whole VOLUME = 0;
constexpr Whole PAN = 1;
constexpr Whole PARAMETERS = 2;

constexpr Float SILENT = -60.0f;
constexpr Float UNITY = 0.0f;
constexpr Float LOUDEST = 6.0f;

constexpr Float LEFT = -100.0f;
constexpr Float CENTRE = 0.0f;
constexpr Float RIGHT = 100.0f;

constexpr Whole GLIDE = 512;

auto offer() -> const PLUGIN::Offer &;

auto gained(Float volume) -> Float;

auto loud(Float amplitude) -> Float;

auto panned(Float pan, Whole channel) -> Float;

auto spoken(Whole parameter, Float value) -> String;

auto read(Whole parameter, const String &run, Float &value) -> Flag;

auto walked(
  void *instance, const Vector<AUDIO::PLUGIN::Event> &events,
  Vector<Vector<Float>> &gains, Whole frames) -> Flag;

struct Peak {
  Float left = 0.0f, right = 0.0f;
};

void noted(void *instance, const Peak &peak);

auto metered(void *instance) -> Peak;

}  // namespace SOUND::STAGE
