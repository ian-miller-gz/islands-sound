// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/seat.hpp>

#include "lane.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float LEDGE = 3.0f;
constexpr Float LINE = 3.0f;
constexpr Float ORIGIN = 0.0f;

struct Seated {
  Vector<VIEWS::Dash> dashes;
  Float scale = 0.0f, deep = 0.0f;
  auto operator==(const Seated &) const -> Bool = default;
};

VIEWS::Sided<Seated> seated;

auto folded(Float share, Float deep) -> Float {
  return ::LEDGE + share * std::max(::ORIGIN, deep - ::LEDGE * 2.0f - ::LINE);
}

void placed(GUI::Handle page, const String &mark, Whole line) {
  const Seated &now = ::seated();
  const VIEWS::Dash &dash = now.dashes[line];
  const Float least = now.scale > ::ORIGIN ? ::LINE / now.scale : ::ORIGIN;
  GUI::set(
    page, mark.c_str(), GUI::Position{dash.at, ::folded(dash.deep, now.deep)});
  GUI::set(page, mark.c_str(), GUI::Extent{std::max(dash.run, least), ::LINE});
}

}  // namespace

void SOUND::VIEWS::LANE::dashed(
  GUI::Handle page, const String &bed, const Overview &read, Float scale,
  Flag fresh) {
  const Float deep = GUI::GET::measured(page, map().c_str()).h;
  Seated now = {read.dashes, scale, deep};
  if (!fresh && now == ::seated()) return;
  ::seated() = std::move(now);
  for (Whole line = 0; line < read.dashes.size(); ++line)
    ::placed(page, GUI::SAC::SEAT::named(bed.c_str(), line), line);
}
