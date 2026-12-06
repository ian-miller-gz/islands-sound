// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <fstream>

#include "inventory.internal.hpp"

namespace {
using namespace SOUND;

using Pulse = int16_t;

constexpr Float PEAK = 32767.0f;
constexpr Whole HEAD = 36;
constexpr Whole SPEC = 16;
constexpr Whole PCM = 1;
constexpr Whole IEEE = 3;
constexpr Whole BYTE = 8;

constexpr uint32_t SEED = 0x9e3779b9u;
constexpr uint32_t STEP = 1664525u;
constexpr uint32_t DRIFT = 1013904223u;
constexpr Float RANGE = 4294967296.0f;

auto drawn(uint32_t &state) -> Float {
  state = state * ::STEP + ::DRIFT;
  return Float(state >> 8) / (::RANGE / 256.0f);
}

auto folded(Float value, uint32_t &state) -> Pulse {
  const Float scaled = std::clamp(value, -1.0f, 1.0f) * ::PEAK;
  if (value == 0.0f) return 0;
  const Float dithered = scaled + ::drawn(state) - ::drawn(state);
  return static_cast<Pulse>(
    std::clamp(std::round(dithered), -::PEAK - 1.0f, ::PEAK));
}

void little(std::ofstream &out, Whole value, Whole width) {
  for (Whole index = 0; index < width; ++index)
    out.put(static_cast<char>((value >> (::BYTE * index)) & 0xffu));
}

void sample(std::ofstream &out, Float value, Flag exact, uint32_t &state) {
  if (exact) return ::little(out, std::bit_cast<uint32_t>(value), 4);
  ::little(out, static_cast<uint16_t>(::folded(value, state)), 2);
}

auto longest(const Vector<Vector<Float>> &lanes) -> Whole {
  Whole frames = 0;
  for (const Vector<Float> &lane : lanes)
    frames = std::max<Whole>(frames, lane.size());
  return frames;
}

}  // namespace

auto SOUND::INVENTORY::RIFF::write(
  const String &path, Whole rate, const Vector<Vector<Float>> &lanes,
  Flag exact) -> Flag {
  std::ofstream out(path, std::ios::binary);
  if (!out || lanes.empty()) return false;
  const Whole frames = ::longest(lanes);
  const Whole width = exact ? sizeof(Float) : sizeof(Pulse);
  const Whole align = lanes.size() * width;
  const Whole bytes = frames * align;
  out.write("RIFF", 4), ::little(out, ::HEAD + bytes, 4), out.write("WAVE", 4);
  out.write("fmt ", 4), ::little(out, ::SPEC, 4);
  ::little(out, exact ? ::IEEE : ::PCM, 2);
  ::little(out, lanes.size(), 2), ::little(out, rate, 4);
  ::little(out, rate * align, 4), ::little(out, align, 2);
  ::little(out, ::BYTE * width, 2);
  out.write("data", 4), ::little(out, bytes, 4);
  uint32_t state = ::SEED;
  for (Whole frame = 0; frame < frames; ++frame)
    for (const Vector<Float> &lane : lanes)
      ::sample(out, frame < lane.size() ? lane[frame] : 0.0f, exact, state);
  return out.good();
}

auto SOUND::INVENTORY::RIFF::clipped(const Vector<Vector<Float>> &lanes)
  -> Whole {
  Whole over = 0;
  for (const Vector<Float> &lane : lanes)
    over += std::ranges::count_if(lane, [](Float value) {
      return value > 1.0f || value < -1.0f;
    });
  return over;
}

auto SOUND::INVENTORY::RIFF::silent(const Vector<Vector<Float>> &lanes)
  -> Flag {
  const Float step = 1.0f / SCALE;
  for (const Vector<Float> &lane : lanes)
    for (const Float value : lane)
      if (value >= step || value <= -step) return false;
  return true;
}
