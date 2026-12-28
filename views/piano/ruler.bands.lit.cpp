// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.ruler.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LIT = "pagestrip", BARE = "clear";

struct Ground {
  Whole count = 0, born = 0;
};

VIEWS::Sided<Ground> grounds;

}  // namespace

auto SOUND::VIEWS::ROLL::RULER::answers() -> Flag {
  return !papered() || MODE::editing();
}

void SOUND::VIEWS::ROLL::RULER::lit(const Vector<Band> &bands, Flag editing) {
  const GUI::Handle page = document();
  ::Ground &ground = ::grounds();
  if (VIEWS::reborn(ground.born)) ground.count = 0;
  if (editing)
    for (; ground.count < bands.size(); ++ground.count)
      GUI::set(page, bands[ground.count].id.c_str(), GUI::Style{::LIT});
  if (editing) return;
  for (; ground.count > 0; --ground.count)
    GUI::set(
      page, tick(overlay(), ground.count - 1).c_str(), GUI::Style{::BARE});
}
