// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "arrangement.internal.hpp"

namespace {
using namespace SOUND;

struct Stood {
  GUI::NGA::Zoom scale;
  GUI::NGA::Pan pan;
  Flag seen = false;
};

VIEWS::Sided<Stood> stood;

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::remember() {
  const GUI::Handle page = document();
  ::stood() = {
    GUI::NGA::GET::zoom(page, board().c_str()),
    GUI::NGA::GET::pan(page, board().c_str()), true};
}

auto SOUND::VIEWS::ARRANGEMENT::regrow() -> Flag {
  if (!VIEWS::regrown() || !::stood().seen) return false;
  const GUI::Handle page = document();
  GUI::NGA::set(page, board().c_str(), ::stood().scale);
  GUI::NGA::set(page, board().c_str(), ::stood().pan);
  return true;
}
