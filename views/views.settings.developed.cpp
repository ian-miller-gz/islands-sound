// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../text.hpp"
#include "developer/developer.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

constexpr STRING::Hot SWITCH = "settings.developer";
constexpr STRING::Hot ON = "settings.developer.on";
constexpr STRING::Hot OFF = "settings.developer.off";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";

}  // namespace

void SOUND::VIEWS::DEVELOPED::turned(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::SWITCH))
    DEVELOPER::stand(!DEVELOPER::standing());
  const Flag on = DEVELOPER::standing();
  GUI::set(page, ::SWITCH, GUI::Text{TEXT::get(on ? ::ON : ::OFF)});
  GUI::set(page, ::SWITCH, GUI::Style{on ? ::LIT : ::PLAIN});
}
