// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.deck.tempo.hpp"
#include "signals.internal.hpp"

namespace {
using namespace SOUND;

const CONSTANTS::Constant CROWD{
  "signals.ruler.room", "Curve bar numbers", 44.0f, 16.0f, 200.0f};

auto barred(Whole pulses) -> String {
  const String number = VIEWS::numbered(TRANSPORT::sections(), Integer(pulses));
  if (number.empty() || !VIEWS::DECK::timed()) return number;
  return TRANSPORT::clocked(TRANSPORT::framed(pulses) / RATE);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::rung() -> Whole {
  return WARP::stepped(AXIS::warped(axis(), ::CROWD));
}

auto SOUND::VIEWS::SIGNALS::marks() -> Vector<GUI::SAC::LADDER::Mark> {
  return WARP::ruled(::barred, AXIS::warped(axis(), ::CROWD));
}
