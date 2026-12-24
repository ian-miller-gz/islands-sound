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
constexpr Exact DEEPEST = 8388607.0;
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
  char bytes[sizeof(Whole)];
  for (Whole index = 0; index < width; ++index)
    bytes[index] = static_cast<char>((value >> (::BYTE * index)) & 0xffu);
  if (Whole(out.rdbuf()->sputn(bytes, Integer(width))) != width)
    out.setstate(std::ios::badbit);
}

void sample(std::ofstream &out, Float value, Whole depth, uint32_t &state) {
  namespace RIFF = INVENTORY::RIFF;
  if (depth == RIFF::EXACT)
    return ::little(out, std::bit_cast<uint32_t>(value), 4);
  if (depth == RIFF::DEEP) {
    const Exact scaled = std::clamp(Exact(value), -1.0, 1.0) * ::DEEPEST;
    return ::little(out, Whole(std::lround(scaled)), 3);
  }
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
  Whole depth, Flag (*halted)()) -> Flag {
  if (lanes.empty()) return false;
  const Whole frames = ::longest(lanes);
  const uint64_t align = lanes.size() * depth / ::BYTE;
  if (frames * align > LARGEST) return false;
  std::ofstream out(path, std::ios::binary);
  if (!out) return false;
  const Vector<Byte> opening = head(rate, lanes.size(), frames, depth);
  out.write(opening.data(), Integer(opening.size()));
  uint32_t state = ::SEED;
  for (Whole frame = 0; frame < frames; ++frame) {
    if (halted != nullptr && halted()) return false;
    for (const Vector<Float> &lane : lanes)
      ::sample(out, frame < lane.size() ? lane[frame] : 0.0f, depth, state);
  }
  return out.flush().good();
}
