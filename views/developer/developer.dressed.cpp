// SPDX-License-Identifier: AGPL-3.0-or-later
#include "developer.internal.hpp"
#include "developer.sheet.hpp"

void SOUND::VIEWS::DEVELOPER::LAID::dressed(
  GUI::Handle page, const PROPOSALS::Change &change) {
  if (change.dress != SHEET::dress(change.id)) return;
  const PROPOSALS::Change *found =
    standing() ? PROPOSALS::found(change) : nullptr;
  const STRING::Hot key = change.key.c_str();
  for (const String &name : SHEET::heirs(change.id, change.key)) {
    const String value = found == nullptr
                           ? GUI::GET::authored(page, name.c_str(), key)
                           : found->after;
    GUI::restyle(page, name.c_str(), key, value.c_str());
  }
}
