// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../plugin.hpp"
#include "../shape.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;

constexpr Float MISS = PLUGIN::FULL / 2048.0f;

constexpr Whole STILL = RATE / 16;

auto single(const Vector<Turn> &points) -> Vector<Turn> {
  Vector<Turn> kept;
  for (const Turn &point : points) {
    if (!kept.empty() && kept.back().at == point.at) kept.pop_back();
    kept.push_back(point);
  }
  return kept;
}

auto jumped(const Vector<Turn> &points) -> Vector<Turn> {
  Vector<Turn> kept;
  for (Turn point : points) {
    point.shape = SHAPE::HOLD;
    if (kept.empty() || kept.back().value != point.value) kept.push_back(point);
  }
  return kept;
}

auto rested(const Vector<Turn> &points) -> Vector<Turn> {
  Vector<Turn> kept;
  for (Turn point : points) {
    point.shape = SHAPE::LINE;
    if (!kept.empty() && point.at > kept.back().at + ::STILL) {
      Turn still = kept.back();
      still.at = point.at - CONTROL::GRAIN;
      kept.push_back(still);
    }
    kept.push_back(point);
  }
  return kept;
}

auto missed(const Turn &one, const Turn &two, const Turn &point) -> Float {
  const Float along =
    Float(point.at - one.at) / Float(two.at > one.at ? two.at - one.at : 1);
  return std::abs(one.value + (two.value - one.value) * along - point.value);
}

auto worst(const Vector<Turn> &points, Whole one, Whole two) -> Whole {
  Whole found = one;
  Float most = ::MISS;
  for (Whole at = one + 1; at < two; ++at) {
    const Float miss = ::missed(points[one], points[two], points[at]);
    if (miss <= most) continue;
    most = miss;
    found = at;
  }
  return found;
}

auto needed(const Vector<Turn> &points) -> Vector<Flag> {
  Vector<Flag> kept(points.size(), false);
  kept.front() = kept.back() = true;
  Vector<Span> spans = {{0, points.size() - 1}};
  while (!spans.empty()) {
    const Span span = spans.back();
    spans.pop_back();
    const Whole at = ::worst(points, span.from, span.to);
    if (at == span.from) continue;
    kept[at] = true;
    spans.push_back({span.from, at});
    spans.push_back({at, span.to});
  }
  return kept;
}

}  // namespace

auto SOUND::COMMANDS::RIDE::thinned(const Vector<Turn> &points, Flag stepped)
  -> Vector<Turn> {
  if (stepped) return ::jumped(::single(points));
  const Vector<Turn> whole = ::rested(::single(points));
  if (whole.size() < 2) return ::jumped(whole);
  const Vector<Flag> kept = ::needed(whole);
  Vector<Turn> left;
  for (Whole at = 0; at < whole.size(); ++at)
    if (kept[at]) left.push_back(whole[at]);
  left.back().shape = SHAPE::HOLD;
  return left;
}
