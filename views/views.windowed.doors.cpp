// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.internal.hpp"
#include "views.split.regions.hpp"
#include "views.windows.hpp"

namespace {
using namespace SOUND;

struct Door {
  STRING::Hot id = "";
  Whole region = NONE;
};

constexpr Door DOORS[] = {
  {"views.pop", VIEWS::SPLIT::UPPER}, {"split.pop", VIEWS::SPLIT::BELOW}};

}  // namespace

void SOUND::VIEWS::WINDOWS::doors() {
  if (current() != HOME) return;
  const GUI::Handle page = sheet();
  for (const ::Door &door : ::DOORS)
    if (GUI::GET::clicked(page, door.id)) return void(pop(door.region));
}
