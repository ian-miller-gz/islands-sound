// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "developer.node.hpp"
#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace NODE = SOUND::VIEWS::DEVELOPER::NODE;
using PROPOSALS::Change;

struct Kept {
  GUI::Handle page = GUI::NONE;
  String id;
  GUI::Look look;
};

Vector<Kept> kept;

void keep(GUI::Handle page, const String &id) {
  const auto same = [&](const Kept &one) {
    return one.page == page && one.id == id;
  };
  if (std::ranges::none_of(::kept, same))
    ::kept.push_back({page, id, GUI::GET::look(page, id.c_str())});
}

void moved(GUI::Handle page, const String &id, const Change &change) {
  GUI::Look look = GUI::GET::look(page, id.c_str());
  Float *field = NODE::field(look.properties, change.key);
  Float before = 0.0f, after = 0.0f;
  if (
    field == nullptr || !DEVELOPER::number(change.before, before) ||
    !DEVELOPER::number(change.after, after))
    return;
  *field += after - before;
  GUI::put(page, id.c_str(), look);
}

void written(GUI::Handle page, const String &id, const Change &change) {
  const STRING::Hot name = id.c_str();
  if (change.key == NODE::STYLE) {
    if (GUI::GET::entry(page, name).style == change.before)
      GUI::set(page, name, GUI::Style{change.after.c_str()});
  } else if (change.key == NODE::VISIBLE) {
    GUI::set(page, name, GUI::Visibility{change.after == NODE::YES});
  } else if (change.key == NODE::TEXT) {
    if (GUI::GET::text(page, name) == change.before)
      GUI::set(page, name, GUI::Text{change.after});
  } else {
    ::moved(page, id, change);
  }
}

void pass(GUI::Handle page, Flag styles) {
  for (const Change &change : PROPOSALS::held()) {
    if (change.what != PROPOSALS::NODE) continue;
    if ((change.key == NODE::STYLE) != styles) continue;
    for (const String &id : DEVELOPER::SHEET::bodies(page, change.id)) {
      if (GUI::GET::entry(page, id.c_str()).id.empty()) continue;
      ::keep(page, id);
      ::written(page, id, change);
    }
  }
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::LAID::over(GUI::Handle page) {
  ::pass(page, true);
  ::pass(page, false);
}

void SOUND::VIEWS::DEVELOPER::LAID::back() {
  for (const Kept &one : std::views::reverse(::kept))
    GUI::put(one.page, one.id.c_str(), one.look);
  ::kept.clear();
}
