// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numeric>

#include "stretch.internal.hpp"

namespace {
using namespace SOUND;

struct Table {
  Whole from = 0, to = 0;
  Whole before = 0, taps = 0;
  Vector<Exact> gains, weights;
};

auto tabled(Whole from, Whole to) -> Table {
  const Whole shared = std::gcd(from, to);
  Table table = {.from = from / shared, .to = to / shared};
  const Exact cutoff = std::min(1.0, Exact(to) / Exact(from));
  table.before = Whole(std::ceil(STRETCH::CROSSINGS / cutoff));
  table.taps = 2 * table.before + 1;
  for (Whole phase = 0; phase < table.to; ++phase) {
    Exact weight = 0.0;
    for (Whole tap = 0; tap < table.taps; ++tap) {
      const Exact apart =
        Exact(phase) / Exact(table.to) + Exact(table.before) - Exact(tap);
      table.gains.push_back(STRETCH::kernel(apart, cutoff));
      weight += table.gains.back();
    }
    table.weights.push_back(weight);
  }
  return table;
}

auto summed(
  const Vector<Float> &lane, const Table &table, Whole place, Whole phase)
  -> Float {
  const Exact *gains = &table.gains[phase * table.taps];
  Exact sum = 0.0, weight = 0.0;
  const Flag inside =
    place >= table.before && place + table.before < lane.size();
  if (inside) {
    const Float *samples = &lane[place - table.before];
    for (Whole tap = 0; tap < table.taps; ++tap)
      sum += gains[tap] * Exact(samples[tap]);
    return Float(sum / table.weights[phase]);
  }
  for (Whole tap = 0; tap < table.taps; ++tap) {
    const Whole at = place + tap;
    if (at < table.before || at - table.before >= lane.size()) continue;
    sum += gains[tap] * Exact(lane[at - table.before]);
    weight += gains[tap];
  }
  return weight == 0.0 ? 0.0f : Float(sum / weight);
}

}  // namespace

auto SOUND::STRETCH::rated(Whole frames, Whole from, Whole to) -> Whole {
  if (from == to || from == 0 || to == 0) return frames;
  return Whole(std::ceil(Exact(frames) / (Exact(from) / Exact(to))));
}

auto SOUND::STRETCH::rated(
  const Vector<Float> &lane, Whole from, Whole to, Halt halt) -> Vector<Float> {
  if (from == to || from == 0 || to == 0 || lane.empty()) return lane;
  const Exact step = Exact(from) / Exact(to);
  const Whole frames = rated(Whole(lane.size()), from, to);
  if (to / std::gcd(from, to) > frames)
    return resampled(lane, step, frames, halt);
  const Table table = ::tabled(from, to);
  Vector<Float> made(frames);
  Whole place = 0, phase = 0;
  for (Whole at = 0; at < frames; ++at) {
    if (at % WATCH == 0 && halted(halt)) break;
    made[at] = ::summed(lane, table, place, phase);
    phase += table.from;
    place += phase / table.to;
    phase %= table.to;
  }
  return made;
}
