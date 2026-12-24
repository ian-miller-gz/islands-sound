// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "piano.overview.hpp"
#include "piano.spans.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;
namespace OVERVIEW = SOUND::VIEWS::ROLL::OVERVIEW;

constexpr Float ORIGIN = 0.0f;

auto placed(Whole frames) -> Float {
  return OVERVIEW::pulsed(ROLL::opened(frames));
}

void scrolled(Float at) {
  const Whole pulse = at <= ::ORIGIN ? 0 : Whole(at * Float(ROLL::GRAIN));
  const Whole system = SYSTEMS::placed(pulse).system;
  GUI::NGA::set(
    VIEWS::document(), ROLL::board().c_str(),
    GUI::NGA::Pan{::ORIGIN, SYSTEMS::GET::systems()[system].north});
}

void paged(VIEWS::Overview &read) {
  const SYSTEMS::Seen seen = SYSTEMS::GET::seen();
  read.from = OVERVIEW::pulsed(seen.from);
  read.to = OVERVIEW::pulsed(seen.to);
  read.wide = OVERVIEW::pulsed(read.reach);
  read.scrolled = ::scrolled;
}

}  // namespace

auto SOUND::VIEWS::ROLL::overview() -> VIEWS::Overview {
  const Flag stood = pin(true);
  const OVERVIEW::Drawn &drawn = OVERVIEW::drawn();
  Overview read;
  read.placed = ::placed;
  read.reach = std::max(TRANSPORT::barred(0).to, drawn.reach);
  read.dashes = drawn.dashes;
  if (papered()) ::paged(read);
  pin(stood);
  return read;
}
