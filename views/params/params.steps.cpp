// SPDX-License-Identifier: AGPL-3.0-or-later
#include "params.internal.hpp"

void SOUND::VIEWS::RACK::door(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) {
  const String id = cell + "." + STEPPED;
  const Flag shown = RIG::listed(standing.published);
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (shown && RIG::asked(page, cell)) return raise(page, id, row);
  seated(page, id, row);
}
