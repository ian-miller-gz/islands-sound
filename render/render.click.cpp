// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>

#include <threads.hpp>

#include "render.click.hpp"

namespace {
using namespace SOUND;

constexpr Float BEAT = 1000.0f, ACCENT = 1500.0f, LEVEL = 0.4f;
constexpr Whole LASTS = RATE / 50;
constexpr double MINUTE = 60.0;

Float tick[RENDER::BLOCK];
Whole left = 0, sung = 0;
Float pitch = ::BEAT;
THREADS::Shared<Whole> strokes{0}, accents{0};

void struck(Flag accent) {
  ::left = ::LASTS;
  ::sung = 0;
  ::pitch = accent ? ::ACCENT : ::BEAT;
  ::strokes.fetch_add(1);
  if (accent) ::accents.fetch_add(1);
}

auto voiced() -> Float {
  if (::left == 0) return 0.0f;
  const Float level = ::LEVEL * Float(::left) / Float(::LASTS);
  const Float turn =
    2.0f * std::numbers::pi_v<Float> * ::pitch * Float(::sung) / Float(RATE);
  ++::sung;
  --::left;
  return level * std::sin(turn);
}

void counted(const TRANSPORT::Click &click, Whole elapsed) {
  if (click.stroke == 0 || elapsed % click.stroke != 0) return;
  ::struck(elapsed / click.stroke % click.bar == 0);
}

auto beaten(const TRANSPORT::Statement &want, double position) -> double {
  const double pace = double(want.tempo) / (::MINUTE * double(RATE));
  const double quarters =
    double(want.beats) + (position - double(want.anchor)) * pace;
  return std::floor(
    (quarters - double(want.click.origin)) / double(want.click.pulse));
}

void rolled(const TRANSPORT::Statement &want, Whole position) {
  const double beat = ::beaten(want, double(position));
  if (beat < 0.0 || beat == ::beaten(want, double(position) - 1.0)) return;
  ::struck(Whole(beat) % want.click.bar == 0);
}

auto placed(const TRANSPORT::Statement &want, Whole position) -> Whole {
  const Whole span = want.to > want.from ? want.to - want.from : 0;
  if (!want.looping || span == 0 || position < want.to) return position;
  return want.from + (position - want.to) % span;
}

}  // namespace

auto SOUND::RENDER::CLICK::ticked(const TRANSPORT::Statement &want, Whole run)
  -> const Float * {
  const Whole held = TRANSPORT::counting();
  const Flag rolling = want.playing && want.click.sounding;
  if (held == NONE && !rolling && ::left == 0) return nullptr;
  for (Whole frame = 0; frame < run && frame < RENDER::BLOCK; ++frame) {
    if (held != NONE)
      ::counted(want.click, held + frame);
    else if (rolling)
      ::rolled(want, ::placed(want, TRANSPORT::started() + frame));
    ::tick[frame] = ::voiced();
  }
  return ::tick;
}

auto SOUND::RENDER::CLICK::struck() -> Struck {
  return {::strokes.load(), ::accents.load()};
}
