// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../arrangement/arrangement.face.hpp"
#include "../lane/lane.face.hpp"
#include "../views.split.regions.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float WHOLE = 0.0f;

auto standers() -> Vector<const VIEWS::View *> {
  return {&VIEWS::ARRANGEMENT::face(), &VIEWS::LANE::face()};
}

void placed(GUI::Handle page, STRING::Hot root) {
  const GUI::Position at = GUI::GET::position(page, root);
  const GUI::Extent size = GUI::GET::extent(page, root);
  if (at.y != ::WHOLE) GUI::set(page, root, GUI::Position{at.x, ::WHOLE});
  if (size.h != ::WHOLE) GUI::set(page, root, GUI::Extent{size.w, ::WHOLE});
}

}  // namespace

auto SOUND::VIEWS::ARRANGER::facing(Whole region) -> const View & {
  return paged(region) == NONE ? ARRANGEMENT::face() : LANE::face();
}

void SOUND::VIEWS::ARRANGER::stand(GUI::Handle page) {
  using namespace SOUND::VIEWS;
  const Whole region = ARRANGER::region();
  const View &face = facing(region);
  for (const View *unit : ::standers()) {
    show(*unit, unit == &face);
    if (TOOLS::serves()) TOOLS::show(unit->name, unit == &face);
  }
  ::placed(page, face.name);
  if (paged(region) != NONE) LANE::paged(paged(region));
  const Hearing hearing(region);
  face.run();
}
