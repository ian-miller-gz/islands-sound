// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../pace.hpp"

#include <algorithm>
#include <chrono>

namespace {
using namespace SOUND;

constexpr Whole BIAS = Whole(1) << 44;

constexpr Whole WINDOW = RATE / 2;

constexpr Whole MICRO = 1000, MILLI = 1000;

}  // namespace

auto SOUND::PACE::instant() -> Whole {
  using namespace std::chrono;
  return Whole(
    duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count());
}

auto SOUND::PACE::framed(Whole instant) -> Whole {
  return instant / ::MICRO * (RATE / ::MILLI) / ::MILLI;
}

void SOUND::PACE::clear(Line &line) {
  line.here = line.before = NONE;
  line.opened = 0;
  line.low.store(NONE);
}

void SOUND::PACE::told(Line &line, Whole instant, Whole count) {
  const Whole late = framed(instant) + ::BIAS - count;
  if (line.here == NONE || count - line.opened >= ::WINDOW) {
    line.before = line.here;
    line.here = late;
    line.opened = count;
  }
  line.here = std::min(line.here, late);
  line.low.store(std::min(line.here, line.before));
}

auto SOUND::PACE::count(const Line &line, Whole framed) -> Whole {
  const Whole low = line.low.load();
  return low == NONE ? NONE : framed + ::BIAS - low;
}

auto SOUND::PACE::due(const Line &line, Whole count) -> Whole {
  const Whole low = line.low.load();
  return low == NONE ? NONE : count + low - ::BIAS;
}
