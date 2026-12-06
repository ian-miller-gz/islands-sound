// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <iterator>
#include <numbers>

#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;

constexpr Float TOP = Float(RATE) / Float(RADIX);
constexpr Float MELS = 2595.0f, KNEE = 700.0f;
constexpr Float DECADE = std::numbers::ln10_v<Float>;

struct Map {
  Float (*forward)(Float hz);
  Float (*inverse)(Float along);
};

constexpr Map MAPS[] = {
  {[](Float hz) -> Float { return hz; },
   [](Float along) -> Float { return along; }},
  {[](Float hz) -> Float { return std::log2(hz / LOW); },
   [](Float along) -> Float { return LOW * std::exp2(along); }},
  {[](Float hz) -> Float { return MELS * std::log1p(hz / KNEE) / DECADE; },
   [](Float along) -> Float {
     return KNEE * std::expm1(along / MELS * DECADE);
   }},
};
static_assert(std::size(MAPS) == std::size(SCALES));

auto mapped(const Settings &settings) -> const Map & {
  return MAPS
    [settings.scale < std::size(MAPS) ? settings.scale : SPECTRUM::SCALE];
}

auto bottom(const Settings &settings) -> Float {
  return ::mapped(settings).forward(settings.scale == LINEAR ? 0.0f : LOW);
}

auto span(const Settings &settings) -> Float {
  return ::mapped(settings).forward(TOP) - ::bottom(settings);
}

}  // namespace

auto SOUND::SPECTRUM::reach(const Settings &settings, Float along) -> Float {
  return ::mapped(settings).inverse(
    ::bottom(settings) + along * ::span(settings));
}

auto SOUND::SPECTRUM::centre(const Settings &settings, Whole bands, Whole band)
  -> Float {
  return reach(settings, (Float(band) + HALF) / Float(bands));
}

auto SOUND::SPECTRUM::band(const Settings &settings, Whole bands, Float hz)
  -> Float {
  const Float along = ::mapped(settings).forward(hz) - ::bottom(settings);
  return along / ::span(settings) * Float(bands);
}
