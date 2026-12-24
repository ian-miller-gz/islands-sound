// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../control.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.hpp"
#include "views.offset.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;
using JOURNAL::Fault;

constexpr STRING::Hot NOTHING = "told.take.nothing";
constexpr STRING::Hot LOST = "told.take.lost";
constexpr STRING::Hot FULL = "told.take.full";
constexpr STRING::Hot BARRED = "told.take.barred";

Whole told = 0;
Fault fault = Fault::NONE;

void faulted() {
  const Fault now =
    CONTROL::reel().taking ? JOURNAL::GET::fault() : Fault::NONE;
  if (now == std::exchange(::fault, now) || now == Fault::NONE) return;
  VIEWS::TOLD::say(TEXT::get(now == Fault::FULL ? ::FULL : ::BARRED));
}

void landed() {
  const COMMANDS::Outcome &last = COMMANDS::outcome();
  if (last.takes == std::exchange(::told, last.takes)) return;
  if (last.lost != 0)
    return VIEWS::TOLD::say(
      TEXT::fill(::LOST, std::format("{:.2f}", TRANSPORT::seconds(last.lost))));
  if (!last.kept) VIEWS::TOLD::say(TEXT::get(::NOTHING));
}

}  // namespace

auto SOUND::VIEWS::gripped() -> Flag {
  for (Whole window = 0; window < WINDOWS::COUNT; ++window) {
    const WINDOWS::Stand stand(window);
    const GUI::Handle page = document();
    if (page != GUI::NONE && GUI::GET::held(page)) return true;
  }
  return false;
}

void SOUND::VIEWS::taken() {
  CONTROL::grip(gripped());
  ::faulted();
  ::landed();
  OFFSET::measured();
}
