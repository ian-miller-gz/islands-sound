// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../score.hpp"
#include "trace/trace.face.hpp"
#include "views.crumbs.hpp"
#include "views.internal.hpp"
#include "views.split.hpp"
#include "views.tooltips.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

struct Door {
  STRING::Hot id = "";
  Whole region = NONE;
};

constexpr Door DOORS[] = {{"views.crumbs", UPPER}, {"split.crumbs", BELOW}};

constexpr STRING::Hot IDLE = "views.crumbs.idle";

auto stands(Whole region) -> Flag {
  if (region == BELOW) return VIEWS::SPLIT::lower() != NONE;
  return !String(VIEWS::standing()).empty();
}

void served(GUI::Handle page, const ::Door &door) {
  const Vector<String> parts = VIEWS::CRUMBS::parts(door.region);
  VIEWS::CRUMBS::doors(page, door.id, parts, door.region);
  if (GUI::GET::clicked(page, door.id)) VIEWS::TRACE::unscope(door.region);
  const Flag scoped = VIEWS::TRACE::scoped(door.region);
  GUI::TIP::note(
    page, door.id, scoped ? String() : VIEWS::TOOLTIPS::filled(::IDLE));
  const Flag shown = !parts.empty();
  if (GUI::GET::visibility(page, door.id) != shown)
    GUI::set(page, door.id, GUI::Visibility{shown});
}

}  // namespace

auto SOUND::VIEWS::CRUMBS::parts(Whole region) -> Vector<String> {
  return ::stands(region) ? TRACE::crumbs(region) : Vector<String>();
}

auto SOUND::VIEWS::CRUMBS::read(Whole region) -> String {
  String said;
  for (const String &part : parts(region))
    said += (said.empty() ? "" : APART) + part;
  return said;
}

void SOUND::VIEWS::CRUMBS::frame() {
  const GUI::Handle page = sheet();
  for (const ::Door &door : ::DOORS) ::served(page, door);
}
