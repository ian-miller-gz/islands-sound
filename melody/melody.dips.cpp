// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float LOWEST = 58.0f, HIGHEST = 3200.0f;
constexpr Whole SHORT = Whole(SAMPLED / HIGHEST);
constexpr Whole LONG = Whole(SAMPLED / LOWEST);
constexpr Whole LANES = 8;
constexpr Whole SUM = 96 * LANES;
constexpr Float DEEP = 0.5f;
constexpr Float CONCERT = 440.0f, REFERENCE = 69.0f;
constexpr Whole PERCENT = 100;
constexpr Float FAINT = 1.0e-7f;

struct Reader {
  const Vector<Float> &mono;
  Vector<Exact> sums;
  Vector<Float> curve = Vector<Float>(LONG + 2, 1.0f);
};

auto multiplied(const Float *one, const Float *two) -> Float {
  Float sums[LANES] = {};
  for (Whole at = 0; at < SUM; at += LANES)
    for (Whole lane = 0; lane < LANES; ++lane)
      sums[lane] += one[at + lane] * two[at + lane];
  Float sum = 0.0f;
  for (const Float part : sums) sum += part;
  return sum;
}

auto energy(const Reader &reader, Whole from) -> Float {
  return Float(reader.sums[from + SUM] - reader.sums[from]);
}

void differ(Reader &reader, Whole middle) {
  for (Whole lag = SHORT - 1; lag <= LONG + 1; ++lag) {
    const Whole from = middle - (SUM + lag) / 2;
    const Float both = ::energy(reader, from) + ::energy(reader, from + lag);
    const Float *one = reader.mono.data() + from;
    reader.curve[lag] =
      both > FAINT ? 1.0f - 2.0f * ::multiplied(one, one + lag) / both : 1.0f;
  }
}

auto dipped(const Vector<Float> &curve, Whole lag) -> Dip {
  const Float before = curve[lag - 1], at = curve[lag], after = curve[lag + 1];
  const Float bend = before - at - at + after;
  const Float off = bend > 0.0f ? HALF * (before - after) / bend : 0.0f;
  const Float period = Float(lag) + off;
  return {
    .pitch = REFERENCE + Float(CLASSES) * std::log2(SAMPLED / period / CONCERT),
    .cost = std::max(at - HALF * HALF * (before - after) * off, 0.0f)};
}

auto found(Reader &reader, Whole middle) -> Vector<Dip> {
  ::differ(reader, middle);
  Vector<Dip> found;
  for (Whole lag = SHORT; lag <= LONG; ++lag)
    if (
      reader.curve[lag] < DEEP && reader.curve[lag] <= reader.curve[lag - 1] &&
      reader.curve[lag] < reader.curve[lag + 1])
      found.push_back(::dipped(reader.curve, lag));
  return weighed(std::move(found));
}

}  // namespace

auto SOUND::MELODY::dips(const Vector<Float> &mono, Watch watch)
  -> Vector<Vector<Dip>> {
  constexpr Whole ROOM = (SUM + LONG) / 2 + LANES;
  Vector<Float> padded(ROOM, 0.0f);
  padded.insert(padded.end(), mono.begin(), mono.end());
  padded.resize(padded.size() + ROOM, 0.0f);
  Reader reader{.mono = padded, .sums = Vector<Exact>(padded.size() + 1, 0.0)};
  for (Whole at = 0; at < padded.size(); ++at)
    reader.sums[at + 1] = reader.sums[at] + Exact(padded[at]) * padded[at];
  Vector<Vector<Dip>> dips(mono.size() / STRIDE);
  for (Whole hop = 0; hop < dips.size(); ++hop) {
    if (watch != nullptr && !watch(hop * PERCENT / dips.size())) return {};
    dips[hop] = ::found(reader, ROOM + hop * STRIDE);
  }
  return dips;
}
