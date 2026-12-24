// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>

#include "../transport.hpp"
#include "views.hpp"

namespace {
using namespace SOUND;
using Wall = std::chrono::steady_clock;

constexpr Float PULL = 3.0f;

Float drawn = 0.0f;
Float last = 0.0f;
Float gain = 0.0f;
Whole placed = 0;
Flag standing = false;
Wall::time_point seen;

auto elapsed() -> Float {
  const Wall::time_point now = Wall::now();
  const Float spent = std::chrono::duration<Float>(now - ::seen).count();
  ::seen = now;
  return spent;
}

}  // namespace

auto SOUND::VIEWS::eased(Float held, Float wanted) -> Float {
  const Float gap = wanted - held;
  return gap < SETTLE && gap > -SETTLE ? wanted : held + gap * EASE;
}

void SOUND::VIEWS::glide() {
  const TRANSPORT::Marker mark = TRANSPORT::marker();
  const Float reading = Float(mark.position), spent = ::elapsed();
  const Flag fell = reading < ::last;
  const Flag put = mark.locates != ::placed;
  if (!mark.playing) ::gain = 0.0f;
  if (!put) ::gain = std::max(::gain, reading - ::last);
  ::last = reading;
  ::placed = mark.locates;
  if (!mark.playing || !::standing || fell || put) {
    ::standing = true;
    ::drawn = reading;
    return;
  }
  ::drawn += spent * Float(RATE);
  ::drawn += (reading - ::drawn) * std::min(spent * ::PULL, 1.0f);
  ::drawn = std::min(::drawn, reading + ::gain);
}

auto SOUND::VIEWS::clock() -> Whole {
  return ::drawn <= 0.0f ? 0 : Whole(::drawn + 0.5f);
}

auto SOUND::VIEWS::instant() -> Whole {
  return TRANSPORT::marker().playing ? clock() : TRANSPORT::mark();
}
