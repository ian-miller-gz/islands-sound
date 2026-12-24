// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "contour.desk.internal.hpp"

namespace {
using namespace SOUND;
using CONTOUR::Found;

struct Reading {
  Whole mark = 0;
  Float ratio = 0.0f;
  Integer cents = 0;
  Vector<Found> founds;
};

const Vector<Found> NOTHING;
constexpr Whole MOST = 256;
Vector<Reading> readings;

}  // namespace

auto SOUND::CONTOUR::DESK::Source::operator==(const Source &other) const
  -> Flag {
  return lanes.same(other.lanes) && ratio == other.ratio &&
         cents == other.cents;
}

auto SOUND::CONTOUR::DESK::kept(const Source &source) -> const Vector<Found> * {
  if (source.unread) return nullptr;
  if (source.lanes.empty()) return &::NOTHING;
  const auto at = std::ranges::find_if(::readings, [&](const Reading &one) {
    return one.mark == source.lanes.mark() && one.ratio == source.ratio &&
           one.cents == source.cents;
  });
  return at == ::readings.end() ? nullptr : &at->founds;
}

void SOUND::CONTOUR::DESK::keep(const Source &source, Vector<Found> &&founds) {
  if (::readings.size() == ::MOST) ::readings.erase(::readings.begin());
  ::readings.push_back(
    {source.lanes.mark(), source.ratio, source.cents, std::move(founds)});
}

void SOUND::CONTOUR::DESK::clear() { ::readings.clear(); }
