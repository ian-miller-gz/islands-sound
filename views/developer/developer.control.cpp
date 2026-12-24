// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "developer.node.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace NODE = DEVELOPER::NODE;
namespace PANEL = DEVELOPER::PANEL;
using DEVELOPER::Control;

constexpr STRING::Hot BODY = "developer.control", EMPTY = "developer.empty";
constexpr STRING::Hot ID = "developer.id", KIND = "developer.kind";
constexpr STRING::Hot PARENT = "developer.parent";
constexpr STRING::Hot BENEATH = "developer.beneath";
constexpr STRING::Hot SHOWN = "developer.shown";
constexpr STRING::Hot SHOW = "developer.shown.show";
constexpr STRING::Hot RESTORE = "developer.restore";

void pressed(const Control &control, const GUI::Entry &entry) {
  const GUI::Handle panel = DEVELOPER::panel();
  const Flag visible = NODE::shown(NODE::VISIBLE) == NODE::YES;
  GUI::set(panel, ::SHOWN, GUI::Text{TEXT::get(visible ? ::SHOWN : ::SHOW)});
  if (GUI::GET::clicked(panel, ::SHOWN))
    NODE::turn(NODE::VISIBLE, visible ? NODE::NO : NODE::YES);
  if (GUI::GET::clicked(panel, ::RESTORE)) NODE::restore();
  if (GUI::GET::clicked(panel, ::BENEATH)) DEVELOPER::PICK::beneath();
  if (GUI::GET::clicked(panel, ::PARENT) && !entry.parent.empty())
    DEVELOPER::choose({entry.parent, control.below});
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::control() {
  const GUI::Handle panel = DEVELOPER::panel();
  const Control control = chosen();
  const GUI::Entry entry =
    GUI::GET::entry(DEVELOPER::page(control), control.id.c_str());
  const Flag here = paged() == PAGE::CONTROL, stands = !entry.id.empty();
  GUI::set(panel, ::EMPTY, GUI::Visibility{here && !stands});
  GUI::set(panel, ::BODY, GUI::Visibility{here && stands});
  if (!here || !stands) return;
  LETTERS::fit(panel, ::ID, control.id);
  LETTERS::fit(panel, ::KIND, TEXT::fill(::KIND, entry.kind, entry.parent));
  PANEL::strings();
  PANEL::numbers();
  ::pressed(control, entry);
}
