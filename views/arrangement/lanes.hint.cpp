// SPDX-License-Identifier: AGPL-3.0-or-later
#include "arrangement.internal.hpp"

namespace {

constexpr STRING::Hot HINT = "arrangement.hint";
constexpr STRING::Hot SAID = "Drag along lanes: draw clips";

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::hint() {
  const GUI::Handle page = VIEWS::document();
  const String wanted = boxes().empty() ? ::SAID : "";
  if (String(GUI::GET::text(page, ::HINT)) != wanted)
    GUI::set(page, ::HINT, GUI::Text{wanted});
}
