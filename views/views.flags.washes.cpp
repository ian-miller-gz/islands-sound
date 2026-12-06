// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../commands.hpp"
#include "views.flags.internal.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FLAGS = SOUND::VIEWS::FLAGS;

constexpr STRING::Hot LINE = "wash {} {} {} alpha {}";
constexpr STRING::Hot SHOWN = "shown";
constexpr STRING::Hot HIDDEN = "hidden";
constexpr Float BYTE = 255.0f;

void washes(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::document();
  for (const FLAGS::Seat &seat : FLAGS::stood())
    for (Whole at = 0; at < seat.loops; ++at) {
      const String id =
        FLAGS::numbered(seat.strip, VIEWS::CYCLE, at) + "." + FLAGS::SPAN;
      const Flag shown = GUI::GET::visibility(page, id.c_str());
      const Float alpha = GUI::GET::color(page, id.c_str()).a;
      session.print(std::format(
        ::LINE, seat.strip, at, shown ? ::SHOWN : ::HIDDEN,
        Whole(std::lround(alpha * ::BYTE))));
    }
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{"washes", "", ::washes}});

}  // namespace
