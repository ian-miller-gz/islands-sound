// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.ends.hpp"
#include "piano.easel.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Flag> yielding;

auto under(const String &hover, const String &board, STRING::Hot bed) -> Flag {
  return hover.starts_with(board + "." + bed + ".");
}

}  // namespace

auto SOUND::VIEWS::ROLL::EASEL::yielded(
  GUI::Handle page, const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  if (gesture.opened) {
    const String hover(GUI::GET::hover(page));
    const String board = ROLL::board();
    ::yielding() = ::under(hover, board, VIEWS::ENDS::BED) ||
                   ::under(hover, board, SEAMS::BED);
  }
  const Flag now = ::yielding();
  if (gesture.closed) ::yielding() = false;
  return now;
}
