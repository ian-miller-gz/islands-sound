// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float FULL = 1.0f;
constexpr Whole LAST = 1;

Whole since = NONE;

auto guard() -> Whole {
  static const Whole frames = TIMELINE::guarded();
  return frames;
}

}  // namespace

auto SOUND::RENDER::WRAP::opened(const Walk &walk, Whole frames, Flag jumped)
  -> Whole {
  const Whole risen = jumped ? NONE : ::since;
  if (walk.cut != 0)
    ::since = frames - walk.cut;
  else
    ::since = risen == NONE ? NONE : risen + frames;
  if (::since != NONE && ::since >= ::guard()) ::since = NONE;
  return risen;
}

auto SOUND::RENDER::WRAP::gain(
  const Pass &pass, Whole start, Whole frame, Flag turned) -> Float {
  const Whole at = start + frame;
  Float gain = ::FULL;
  const Whole closes = pass.walk.closes;
  if (closes > at && closes - at <= ::guard())
    gain *= Float(closes - ::LAST - at) / Float(::guard());
  const Whole risen = turned ? frame : pass.risen;
  if (risen == NONE) return gain;
  const Whole into = turned ? risen : risen + frame;
  return into < ::guard() ? gain * Float(into) / Float(::guard()) : gain;
}

void SOUND::RENDER::WRAP::forget() { ::since = NONE; }
