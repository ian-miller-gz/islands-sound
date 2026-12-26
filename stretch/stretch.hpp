// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads.hpp>

#include "../stock.hpp"

namespace SOUND::STRETCH {

constexpr Whole VERSION = 1;

constexpr Whole WINDOW = 2048;
constexpr Whole SEEK = 512;
constexpr Whole JOIN = 480;
constexpr Float OCTAVE = 1200.0f;

struct Span {
  Whole at = 0, frames = 0;
  Integer cents = 0;
};

using Halt = const THREADS::Shared<Flag> *;

auto stretched(
  const Take &take, Float ratio, Integer cents, Halt halt = nullptr) -> Take;

auto spliced(const Take &take, const Vector<Span> &spans, Halt halt = nullptr)
  -> Take;

auto resampled(
  const Vector<Float> &lane, Exact step, Whole frames, Halt halt = nullptr)
  -> Vector<Float>;

auto rated(const Vector<Float> &lane, Whole from, Whole to, Halt halt = nullptr)
  -> Vector<Float>;

auto rated(Whole frames, Whole from, Whole to) -> Whole;

}  // namespace SOUND::STRETCH
