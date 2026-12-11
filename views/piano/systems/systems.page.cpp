// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "../../../transport.hpp"
#include "../piano.internal.hpp"
#include "../piano.paper.hpp"
#include "../piano.rows.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float ORIGIN = 0.0f;

auto reach() -> Whole {
  Whole reach = SCORE::pulsed(VIEWS::clock(), TRANSPORT::held().tempos);
  for (const ROLL::Span &span : ROLL::spans())
    reach = std::max(reach, span.closes);
  return std::min(reach, ROLL::REACH);
}

auto bars() -> Vector<SYSTEMS::Bar> {
  Vector<SYSTEMS::Bar> found;
  for (const TRANSPORT::Section &one : ROLL::sections())
    found.push_back({one.at, one.bar});
  return found;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SYSTEMS::paged() -> Page {
  const GUI::Handle page = VIEWS::document();
  const String id = board();
  const Float zoom = GUI::NGA::GET::zoom(page, id.c_str()).value;
  const GUI::Extent seen = GUI::GET::measured(page, id.c_str());
  const Float wide = zoom > ::ORIGIN ? (seen.w - margin()) / zoom : ::ORIGIN;
  return {
    ROWS::deep(),         ROLL::GET::density(), zoom,      wide,    seen.h,
    ROLL::GET::staffed(), ROLL::GET::pitched(), ::reach(), ::bars()};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::seen() -> Seen {
  const Vector<System> &table = systems();
  const Float pan = GUI::NGA::GET::pan(VIEWS::document(), board().c_str()).y;
  const System &foot = table[held(pan + window().h)];
  return {table[held(pan)].first, foot.last == NONE ? REACH : foot.last};
}
