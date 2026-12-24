// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.ask.hpp"
#include "bands.internal.hpp"
#include "choice.internal.hpp"
#include "outtakes.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;
namespace ARRANGEMENT = SOUND::VIEWS::ARRANGEMENT;
namespace OUTTAKES = SOUND::VIEWS::ARRANGEMENT::OUTTAKES;
using GUI::SAC::STROKE::Gesture;
using OUTTAKES::Plate;

constexpr STRING::Hot TAKEN = "told.outtakes.taken";
constexpr Plate BLANK = {.track = NONE};

VIEWS::Sided<Plate> held;

void dropped(const Plate &plate, const Gesture &gesture) {
  const Whole aimed = OUTTAKES::landed(plate, gesture);
  const Whole at = ARRANGEMENT::snapping() ? ARRANGEMENT::runged(aimed) : aimed;
  if (!COMMANDS::restored(plate.track, plate.lane, plate.out, at))
    VIEWS::TOLD::say(TEXT::get(::TAKEN));
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::pressed(Float across, Float down)
  -> Whole {
  if (!shelved(down)) return NONE;
  const Whole at = framed(across);
  for (Whole row = 0; row < plates().size(); ++row) {
    const Plate &one = plates()[row];
    const Float top = rail(one.band) + depth(one.band) - shelf(one.band);
    if (down < top || down >= top + SHELF) continue;
    if (at >= one.at && at <= one.at + one.frames) return row;
  }
  return NONE;
}

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::landed(
  const Plate &plate, const Gesture &gesture) -> Whole {
  const Whole press = framed(gesture.from.at.x);
  const Whole to = framed(gesture.to.at.x);
  if (to >= press) return plate.at + (to - press);
  return plate.at > press - to ? plate.at - (press - to) : 0;
}

void SOUND::VIEWS::ARRANGEMENT::OUTTAKES::press(const Gesture &gesture) {
  if (!gesture.closed) return;
  const Whole row = pressed(gesture.from.at.x, gesture.from.at.y);
  ::held() = ::BLANK;
  if (row == NONE) return;
  if (gesture.dragged) return ::dropped(Plate(plates()[row]), gesture);
  ARRANGEMENT::chosen({});
  ::held() = plates()[row];
}

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::chosen() -> Whole {
  if (::held().track == NONE || !ARRANGEMENT::chosen().empty()) return NONE;
  for (Whole row = 0; row < plates().size(); ++row)
    if (plates()[row] == ::held()) return row;
  return NONE;
}

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::shed() -> Flag {
  const Whole row = chosen();
  if (row == NONE) return false;
  const Plate one = plates()[row];
  ::held() = ::BLANK;
  return COMMANDS::discarded(one.track, one.lane, one.out);
}
