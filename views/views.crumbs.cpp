// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../score.hpp"
#include "trace/trace.face.hpp"
#include "views.crumbs.hpp"
#include "views.internal.hpp"
#include "views.letters.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

struct Door {
  STRING::Hot id = "";
  Whole region = NONE;
};

constexpr Door DOORS[] = {{"views.crumbs", UPPER}, {"split.crumbs", BELOW}};

auto stands(Whole region) -> Flag {
  if (region == BELOW) return VIEWS::SPLIT::lower() != NONE;
  return !String(VIEWS::standing()).empty();
}

void served(GUI::Handle page, const ::Door &door) {
  VIEWS::CRUMBS::doors(page, door.id, door.region);
  if (GUI::GET::clicked(page, door.id)) VIEWS::TRACE::unscope(door.region);
  const Flag shown = !VIEWS::CRUMBS::read(door.region).empty();
  if (GUI::GET::visibility(page, door.id) != shown)
    GUI::set(page, door.id, GUI::Visibility{shown});
}

}  // namespace

auto SOUND::VIEWS::CRUMBS::read(Whole region) -> String {
  if (!::stands(region)) return {};
  String said;
  for (const String &part : TRACE::crumbs(region))
    said += (said.empty() ? "" : APART) + part;
  return said;
}

void SOUND::VIEWS::CRUMBS::frame() {
  const GUI::Handle page = sheet();
  for (const ::Door &door : ::DOORS) ::served(page, door);
}
