// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include <common/clock.hpp>
#include <island/gui/nga.hpp>

#include "../../score.hpp"
#include "../../transport.hpp"
#include "piano.park.hpp"
#include "piano.playhead.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float SETTLES = 0.07f, CLOSE = 0.5f, TOP = 0.0f;

struct Watch {
  Float down = 0.0f, zoom = 0.0f, goal = 0.0f;
  Whole made = 0, locates = 0;
  Flag moving = false, playing = false, chasing = false;
};

VIEWS::Sided<Watch> watches;

auto pulse() -> Whole {
  return SCORE::pulsed(VIEWS::clock(), TRANSPORT::held().tempos);
}

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str());
}

void lined() {
  const GUI::NGA::Pan held = ::pan();
  const Float at = SYSTEMS::placed(::pulse()).x;
  GUI::NGA::set(
    VIEWS::document(), ROLL::board().c_str(),
    GUI::NGA::Pan{VIEWS::chased(held.x, at, ROLL::window().w), held.y});
}

auto scrolled(const Watch &was, Float down) -> Flag {
  if (was.made != ROLL::SHEET::GET::sheet().made) return false;
  return was.zoom == ROLL::scaled() && std::abs(down - was.down) > ::CLOSE;
}

void turned(Watch &watch, Float down) {
  const SYSTEMS::System &row =
    SYSTEMS::GET::systems()[SYSTEMS::placed(::pulse()).system];
  const ROLL::Sight sight = ROLL::sight();
  const Float top = watch.moving ? watch.goal : down;
  const Flag over = row.north < top + sight.from - ::CLOSE;
  const Flag under = row.north + row.deep > top + sight.to + ::CLOSE;
  if (!over && !under) return;
  const Float most = std::max(::TOP, SYSTEMS::GET::deep() - sight.to);
  watch.goal = std::min(row.north - sight.from, most);
  watch.moving = std::abs(watch.goal - down) > ::CLOSE;
}

auto eased(Watch &watch, Float down) -> Float {
  if (!watch.moving) return down;
  const Float left =
    (watch.goal - down) * std::exp(-CLOCK::GET::delta() / ::SETTLES);
  watch.moving = std::abs(left) > ::CLOSE;
  return watch.moving ? watch.goal - left : watch.goal;
}

void paged() {
  Watch &watch = ::watches();
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  Float down = ::pan().y;
  VIEWS::chased(::TOP, ::TOP, ROLL::window().w);
  if (marker.playing && !watch.playing) VIEWS::resumed();
  if (::scrolled(watch, down)) {
    watch.moving = false;
    VIEWS::wandered();
  }
  const Flag asked = VIEWS::chasing() && !watch.chasing;
  const Flag moved = marker.locates != watch.locates && !marker.playing;
  if (asked || moved || (marker.playing && VIEWS::chasing()))
    ::turned(watch, down);
  down = ::eased(watch, down);
  GUI::NGA::set(
    VIEWS::document(), ROLL::board().c_str(), GUI::NGA::Pan{::pan().x, down});
  watch = {down,           ROLL::scaled(),
           watch.goal,     ROLL::SHEET::GET::sheet().made,
           marker.locates, watch.moving,
           marker.playing, VIEWS::chasing()};
}

}  // namespace

void SOUND::VIEWS::ROLL::chase() { papered() ? ::paged() : ::lined(); }
