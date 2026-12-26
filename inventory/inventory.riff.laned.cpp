// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <istream>

#include "inventory.riff.hpp"

namespace {

constexpr Whole WIDE = 4, DEEP = 3, BITS = 8;
constexpr Float FULL = 32768.0f, DEEPEST = 8388608.0f;

constexpr Whole STRIDE = 65536;

auto valued(const Vector<Byte> &bytes, Whole at, Whole width) -> Float {
  const auto held =
    static_cast<uint32_t>(SOUND::INVENTORY::RIFF::little(bytes, at, width));
  if (width == WIDE) return std::bit_cast<Float>(held);
  if (width == DEEP)
    return Float(static_cast<int32_t>(held << BITS) >> BITS) / DEEPEST;
  return Float(static_cast<int16_t>(held)) / FULL;
}

}  // namespace

auto SOUND::INVENTORY::RIFF::little(
  const Vector<Byte> &bytes, Whole at, Whole width) -> std::uint64_t {
  std::uint64_t value = 0;
  for (Whole index = 0; index < width; ++index)
    value |= std::uint64_t(static_cast<unsigned char>(bytes[at + index]))
             << (BITS * index);
  return value;
}

auto SOUND::INVENTORY::RIFF::laned(
  std::istream &file, const Shape &shape, std::uint64_t from,
  Vector<Vector<Float>> &lanes, Halt halt) -> Flag {
  const Whole align = shape.channels * shape.width;
  const Whole frames = lanes[0].size();
  Vector<Byte> bytes;
  file.clear();
  file.seekg(std::streamoff(shape.at + from * align));
  for (Whole at = 0; at < frames; at += STRIDE) {
    if (halt != nullptr && halt->load()) return false;
    const Whole count = std::min(STRIDE, frames - at);
    bytes.resize(count * align);
    if (!file.read(bytes.data(), std::streamsize(bytes.size()))) return false;
    for (Whole lane = 0; lane < lanes.size(); ++lane)
      for (Whole frame = 0; frame < count; ++frame) {
        const Float value =
          ::valued(bytes, frame * align + lane * shape.width, shape.width);
        lanes[lane][at + frame] = std::isfinite(value) ? value : 0.0f;
      }
  }
  return true;
}
