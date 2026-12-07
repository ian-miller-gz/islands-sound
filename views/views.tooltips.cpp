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
  {"piano.invert", FAMILY::ROLL, "invert"},
  {"piano.reverse", FAMILY::ROLL, "reverse"},
  {"piano.loudness.door", FAMILY::ROLL, "velocity"}};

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

void SOUND::VIEWS::TOOLTIPS::lay(GUI::Handle page) {
  for (const ::Row &row : ::ROWS) {
    const String hint = String(row.control) + GUI::TIP::HINT;
    GUI::set(page, hint.c_str(), GUI::Text{TEXT::fill(hint, ::chords(row))});
  }
}
