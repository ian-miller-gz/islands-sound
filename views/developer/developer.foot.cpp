// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NOTE = "developer.note", COUNTED = "developer.counted";
constexpr STRING::Hot WRITTEN = "developer.exported";
constexpr STRING::Hot REFUSED = "developer.unwritten";
constexpr Char SLASH = '/';

struct Said {
  String line, whole;
  Whole stamp = 0;
};

Said said;

}  // namespace

void SOUND::VIEWS::DEVELOPER::say(const String &line, const String &whole) {
  ::said = {line, whole, PROPOSALS::stamp()};
}

void SOUND::VIEWS::DEVELOPER::PANEL::exported() {
  const String path = PROPOSALS::exported();
  if (path.empty()) return say(TEXT::get(::REFUSED));
  say(TEXT::fill(::WRITTEN, path.substr(path.rfind(::SLASH) + 1)), path);
}

void SOUND::VIEWS::DEVELOPER::PANEL::foot() {
  const GUI::Handle panel = DEVELOPER::panel();
  if (::said.stamp != PROPOSALS::stamp()) ::said = {};
  const String count = TEXT::fill(::COUNTED, PROPOSALS::held().size());
  LETTERS::fit(panel, ::NOTE, ::said.line.empty() ? count : ::said.line);
  GUI::TIP::note(panel, ::NOTE, ::said.whole);
}
