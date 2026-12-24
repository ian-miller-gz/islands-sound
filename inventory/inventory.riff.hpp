// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>
#include <iosfwd>

#include <common.hpp>

namespace SOUND::INVENTORY::RIFF {

constexpr std::uint64_t UNKNOWN = 0xffffffff;

struct Shape {
  Whole format = 0;
  Whole channels = 0;
  Whole rate = 0;
  Whole width = 0;
  std::uint64_t at = 0;
  std::uint64_t size = 0;
  std::uint64_t declared = 0;
};

auto told(std::istream &file) -> Flag;

auto survey(std::istream &file, Shape &shape) -> Flag;

auto laned(
  std::istream &file, const Shape &shape, std::uint64_t from,
  Vector<Vector<Float>> &lanes) -> Flag;

auto little(const Vector<Byte> &bytes, Whole at, Whole width) -> std::uint64_t;

auto head(Whole rate, Whole channels, Whole frames, Whole depth)
  -> Vector<Byte>;

auto converted(const Vector<Float> &lane, Whole rate) -> Vector<Float>;

}  // namespace SOUND::INVENTORY::RIFF
