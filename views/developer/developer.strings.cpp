// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "developer.node.hpp"
#include "developer.panel.hpp"
#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace NODE = DEVELOPER::NODE;
namespace PANEL = DEVELOPER::PANEL;
using DEVELOPER::Control;

constexpr STRING::Hot CATALOGUE = "sound.text";
constexpr STRING::Hot UNREAD = "developer.unread";

struct Run {
  STRING::Hot cell = "", crop = "", head = "", keyed = "", sheeted = "";
  STRING::Hot none = "";
};

constexpr Run LABEL = {"developer.label",         "developer.label.crop",
                       "developer.label.key",     "developer.label.keyed",
                       "developer.label.literal", "developer.label.none"};
constexpr Run TOOLTIP = {"developer.tooltip",      "developer.tooltip.crop",
                         "developer.tooltip.key",  "developer.tooltip.keyed",
                         "developer.tooltip.none", "developer.tooltip.none"};

struct Keys {
  Control of;
  String label, tooltip;
  Flag literal = false;
};

Keys keys;

void sourced(const Control &control) {
  if (::keys.of == control) return;
  const DEVELOPER::SHEET::Line *line =
    DEVELOPER::SHEET::line(DEVELOPER::SHEET::cell(control.id));
  ::keys = {
    .of = control,
    .label = DEVELOPER::WORDING::label(control),
    .tooltip = DEVELOPER::WORDING::tooltip(control),
    .literal = line != nullptr && !line->value(NODE::TEXT).empty()};
}

void reworded(const String &key, const String &run) {
  if (!TEXT::reword(key, run))
    return DEVELOPER::say(TEXT::fill(::UNREAD, run, key));
  PROPOSALS::propose(
    {.what = PROPOSALS::TEXT,
     .id = key,
     .before = TEXT::GET::authored(key),
     .after = run,
     .where = ::CATALOGUE});
}

void worded(const Run &row, const String &key, Flag literal) {
  const GUI::Handle panel = DEVELOPER::panel();
  const STRING::Hot head = !key.empty() ? row.keyed
                           : literal    ? row.sheeted
                                        : row.none;
  VIEWS::LETTERS::fit(panel, row.head, TEXT::fill(head, key));
  GUI::set(panel, row.crop, GUI::Visibility{literal || !key.empty()});
  String run;
  if (PANEL::typed(row.cell, run)) {
    if (!key.empty()) return ::reworded(key, run);
    if (literal) NODE::turn(NODE::TEXT, run);
  }
  PANEL::write(
    row.cell, key.empty() ? NODE::shown(NODE::TEXT) : TEXT::get(key));
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::strings() {
  ::sourced(chosen());
  ::worded(::LABEL, ::keys.label, ::keys.literal && ::keys.label.empty());
  ::worded(::TOOLTIP, ::keys.tooltip, false);
}
