// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/gui/tip.hpp>

#include "../text.hpp"
#include "views.hotkeys.hpp"
#include "views.tooltips.hpp"

namespace {
using namespace SOUND;
namespace HOTKEYS = VIEWS::HOTKEYS;
namespace FAMILY = HOTKEYS::FAMILY;

constexpr STRING::Hot SEPARATOR = ", ";

struct Row {
  STRING::Hot control = "", family = "", act = "";
};

constexpr Row ROWS[] = {
  {"deck.play", FAMILY::TRANSPORT, "play"},
  {"deck.record", FAMILY::TRANSPORT, "record"},
  {"deck.loop", FAMILY::TRANSPORT, "loop"},
  {"deck.click", FAMILY::TRANSPORT, "metronome"},
  {"piano.draw", FAMILY::ROLL, "draw"},
  {"piano.pick", FAMILY::ROLL, "select"},
  {"piano.edit", FAMILY::ROLL, "edit"},
  {"piano.invert", FAMILY::ROLL, "invert"},
  {"piano.reverse", FAMILY::ROLL, "reverse"},
  {"piano.loudness.door", FAMILY::ROLL, "velocity"},
  {"arrangement.draw", FAMILY::ARRANGEMENT, "draw"},
  {"arrangement.select", FAMILY::ARRANGEMENT, "select"},
  {"signals.draw", FAMILY::CURVE, "draw"},
  {"signals.pick", FAMILY::CURVE, "select"},
  {"settings", FAMILY::SESSION, "settings"},
  {"views.split", FAMILY::SPLIT, "split"},
  {"views.mixer", FAMILY::SPLIT, "mixer"},
  {"split", FAMILY::SPLIT, "grip"},
  {"graph.plus", FAMILY::GRAPH, "add"},
  {"graph.browse.up", FAMILY::GRAPH, "up"},
  {"menu.file.new", FAMILY::SESSION, "new session"},
  {"menu.file.open", FAMILY::SESSION, "open session"},
  {"menu.file.save", FAMILY::SESSION, "save"},
  {"menu.file.save-as", FAMILY::SESSION, "save as"},
  {"menu.box.edit", FAMILY::ARRANGEMENT, "edit"},
  {"menu.box.split", FAMILY::ARRANGEMENT, "split"},
  {"menu.box.delete", FAMILY::ARRANGEMENT, "delete"},
  {"menu.outtake.delete", FAMILY::ARRANGEMENT, "delete"},
  {"menu.box.rename", FAMILY::ARRANGEMENT, "rename"},
  {"menu.signals.delete", FAMILY::CURVE, "delete"},
  {"menu.graph.delete", FAMILY::GRAPH, "delete"}};

auto filed(const Row &row, const HOTKEYS::Row &key) -> Flag {
  return std::string_view(key.family) == row.family &&
         std::string_view(key.act) == row.act;
}

auto chords(const Row &row) -> Vector<String> {
  String joined;
  for (const HOTKEYS::Row &key : HOTKEYS::listed()) {
    if (!::filed(row, key)) continue;
    if (!joined.empty()) joined += ::SEPARATOR;
    joined += HOTKEYS::spelled(key.chord);
  }
  if (joined.empty()) return {};
  return {joined};
}

}  // namespace

auto SOUND::VIEWS::TOOLTIPS::filled(const String &key) -> String {
  const String hint = key + GUI::TIP::HINT;
  for (const ::Row &row : ::ROWS)
    if (key == row.control) return TEXT::fill(hint, ::chords(row));
  return TEXT::get(hint);
}

auto SOUND::VIEWS::TOOLTIPS::filled(std::span<const STRING::Hot> keys)
  -> Vector<String> {
  Vector<String> lines;
  for (STRING::Hot key : keys) lines.push_back(filled(String(key)));
  return lines;
}

void SOUND::VIEWS::TOOLTIPS::lay(GUI::Handle page) {
  for (const ::Row &row : ::ROWS) {
    const String hint = String(row.control) + GUI::TIP::HINT;
    GUI::set(page, hint.c_str(), GUI::Text{filled(row.control)});
  }
}

void SOUND::VIEWS::TOOLTIPS::note(
  GUI::Handle page, const String &id, const String &key) {
  GUI::TIP::note(page, id.c_str(), filled(key));
}
