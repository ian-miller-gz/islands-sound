// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../../views.split.regions.hpp"
#include "../piano.internal.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HEAD = "systems {} wrapped {}";
constexpr STRING::Hot LINE =
  "system {} first {} last {} top {:g} deep {:g} wide {:g}";
constexpr STRING::Hot PAGE = "page down {:g} deep {:g}";
constexpr STRING::Hot OPEN = "none";

auto ended(Whole last) -> String {
  return last == NONE ? String(::OPEN) : std::to_string(last);
}

}  // namespace

void SOUND::VIEWS::ROLL::SYSTEMS::systems(SHELL::Session &session) {
  const SPLIT::Turn turn(SPLIT::turned());
  const Vector<System> &table = GET::systems();
  session.print(std::format(::HEAD, table.size(), Whole(GET::wrapped())));
  for (Whole system = 0; system < table.size(); ++system)
    session.print(
      std::format(
        ::LINE, system, table[system].first, ::ended(table[system].last),
        table[system].north, table[system].deep, table[system].wide));
  const Float down = GUI::NGA::GET::pan(document(), board().c_str()).y;
  session.print(std::format(::PAGE, down, GET::deep()));
}
