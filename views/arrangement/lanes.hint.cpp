// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.hpp"
#include "bands.internal.hpp"
#include "boxes.internal.hpp"

namespace {

constexpr STRING::Hot HINT = "arrangement.hint";
constexpr STRING::Hot SAID = "arrangement.hint.said";

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::hint() {
  const GUI::Handle page = VIEWS::document();
  const String wanted = boxes().empty() ? TEXT::get(::SAID) : String();
  if (String(GUI::GET::text(page, ::HINT)) != wanted)
    GUI::set(page, ::HINT, GUI::Text{wanted});
}
