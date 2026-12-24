// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <threads.hpp>
#include <utility>

#include "render.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float FULL = 1.0f;

Whole count = 0;
THREADS::Shared<Whole> begun{0};

Whole met = 0, high = 0, low = 0, gone = 0, last = 0;

auto width() -> Whole {
  static const Whole frames = TIMELINE::guarded();
  return frames;
}

}  // namespace

auto SOUND::RENDER::LATE::arrived() -> Whole { return ++::count; }

void SOUND::RENDER::LATE::known() { ::begun.store(::count); }

void SOUND::RENDER::LATE::opened(Whole frames) {
  const Whole before = std::exchange(::last, frames);
  ::gone += before;
  if (::met == ::high) return;
  ::low = std::exchange(::high, ::met);
  ::gone = before;
}

auto SOUND::RENDER::LATE::rising(Whole entry) -> Flag {
  if (entry <= ::begun.load()) return false;
  ::met = std::max(::met, entry);
  return entry > ::high || (entry > ::low && ::gone < ::width());
}

auto SOUND::RENDER::LATE::gain(Whole entry, Whole frame) -> Float {
  const Whole into = entry > ::high ? frame : ::gone + frame;
  return into < ::width() ? Float(into) / Float(::width()) : ::FULL;
}
