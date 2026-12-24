// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "views.file.hpp"
#include "views.presets.hpp"
#include "views.refusals.hpp"

namespace {
using namespace SOUND;
namespace PLUG = SOUND::COMMANDS::PRESETS;

constexpr STRING::Hot EMPTY = "preset.note.empty";
constexpr STRING::Hot SAVED = "preset.note.saved";
constexpr STRING::Hot LOADED = "preset.note.loaded";
constexpr STRING::Hot DELETED = "preset.note.deleted";

Vector<String> held;

auto refused(const COMMANDS::Answer &told) -> String {
  return told.notice.empty() ? VIEWS::REFUSALS::said(told.line) : told.notice;
}

}  // namespace

auto SOUND::VIEWS::PRESETS::names() -> const Vector<String> & { return ::held; }

void SOUND::VIEWS::PRESETS::listed(
  GUI::Handle page, const String &node, const String &note) {
  ::held = PLUG::names(node);
  GUI::set(page, ROWS, GUI::Rows{::held.size()});
  GUI::set(page, NOTE, GUI::Text{::held.empty() ? TEXT::get(::EMPTY) : note});
}

void SOUND::VIEWS::PRESETS::kept(GUI::Handle page, const String &node) {
  const String name = FILE::trimmed(GUI::GET::text(page, NAME));
  const COMMANDS::Answer told = PLUG::keep(node, name);
  if (!told.done) return void(GUI::set(page, NOTE, GUI::Text{::refused(told)}));
  listed(page, node, TEXT::fill(::SAVED, name));
}

void SOUND::VIEWS::PRESETS::taken(
  GUI::Handle page, const String &node, const String &name) {
  const STRING::Hot refused = PLUG::load(node, name);
  GUI::set(page, NAME, GUI::Text{name});
  listed(
    page, node,
    refused[0] != '\0' ? REFUSALS::said(refused) : TEXT::fill(::LOADED, name));
}

void SOUND::VIEWS::PRESETS::shed(
  GUI::Handle page, const String &node, const String &name) {
  PLUG::drop(node, name);
  listed(page, node, TEXT::fill(::DELETED, name));
}
