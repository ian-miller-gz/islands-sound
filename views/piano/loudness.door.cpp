// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.internal.hpp"
#include "../views.lit.hpp"
#include "piano.loudness.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DOOR = "piano.loudness.door";
constexpr STRING::Hot PLACE = "place";

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::door() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  if (GUI::GET::clicked(page, ::DOOR)) toggle();
  VIEWS::light(page, ::DOOR, GET::opened() ? VIEWS::MARK : ::PLACE);
}
