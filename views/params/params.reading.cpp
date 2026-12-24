// SPDX-License-Identifier: AGPL-3.0-or-later
#include "params.internal.hpp"

auto SOUND::VIEWS::RACK::fitted(
  GUI::Handle page, const String &cell, const Standing &standing) -> String {
  if (RIG::listed(standing.published))
    return RIG::cut(page, cell, standing.said);
  return RIG::fitted(page, cell + "." + DIALLED, standing.said);
}
