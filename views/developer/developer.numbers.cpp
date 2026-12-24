// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "developer.node.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace NODE = DEVELOPER::NODE;
namespace PANEL = DEVELOPER::PANEL;

constexpr STRING::Hot CELL = "developer.{}", NAMED = "developer.{}.name";
constexpr STRING::Hot LIST = "list";
constexpr STRING::Hot GAP = "developer.{}.margin";

void named(STRING::Hot key, Whole pins, Whole far) {
  const String label = std::format(::NAMED, key);
  const String said = pins & far ? std::format(::GAP, key) : label;
  GUI::set(DEVELOPER::panel(), label.c_str(), GUI::Text{TEXT::get(said)});
}

void shown(STRING::Hot key, Flag on) {
  const GUI::Handle panel = DEVELOPER::panel();
  GUI::set(panel, std::format(::CELL, key).c_str(), GUI::Visibility{on});
  GUI::set(panel, std::format(::NAMED, key).c_str(), GUI::Visibility{on});
}

void turned(STRING::Hot key) {
  const String cell = std::format(::CELL, key), shown = NODE::shown(key);
  String run;
  Float value = 0.0f;
  if (PANEL::dragged(cell, shown, value))
    NODE::turn(key, DEVELOPER::number(value));
  else if (PANEL::typed(cell, run) && DEVELOPER::number(run, value))
    NODE::turn(key, DEVELOPER::number(value));
  PANEL::write(cell, NODE::shown(key));
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::numbers() {
  const Control &control = chosen();
  const Flag list =
    GUI::GET::entry(page(control), control.id.c_str()).kind == ::LIST;
  ::shown(NODE::PITCH, list);
  ::shown(NODE::SIZE, !list);
  const Whole pins = GUI::GET::stretch(page(chosen()), chosen().id.c_str());
  ::named(NODE::W, pins, GUI::EDGE::RIGHT);
  ::named(NODE::H, pins, GUI::EDGE::BOTTOM);
  for (STRING::Hot key : NODE::NUMBERS) ::turned(key);
}
