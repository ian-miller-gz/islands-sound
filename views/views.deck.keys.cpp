// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "../graph.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.deck.tempo.hpp"
#include "views.file.hpp"
#include "views.hotkeys.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace KEYS = INPUT::KEYS;

constexpr Whole SPACE = ' ';
constexpr Whole ARM = 'R';
constexpr Whole LOOP = 'L';
constexpr Whole METRONOME = 'M';

void metronome() {
  TRANSPORT::CLICK::sound(!TRANSPORT::CLICK::sounding());
}

struct Key {
  VIEWS::Chord chord;
  void (*act)() = nullptr;
  STRING::Hot name = "";
};

constexpr Key ROWS[] = {
  {{.code = ::SPACE}, VIEWS::DECK::toggle, "play"},
  {{.action = KEYS::HOME}, VIEWS::DECK::home, "start"},
  {{.action = KEYS::ENTER}, VIEWS::DECK::home, "start"},
  {{.code = ::ARM}, VIEWS::DECK::arm, "record"},
  {{.code = ::LOOP}, VIEWS::DECK::loop, "loop"},
  {{.code = ::METRONOME}, ::metronome, "metronome"}};

[[maybe_unused]] const Flag listed =
  VIEWS::HOTKEYS::offer(VIEWS::HOTKEYS::FAMILY::TRANSPORT, ::ROWS);

Flag typing = false, gripped = false;

auto aside() -> Flag {
  return ::typing || VIEWS::ASK::busy() || VIEWS::FILE::sheeted() ||
         VIEWS::FILE::shelved() || VIEWS::MENU::standing();
}

auto spoken(const VIEWS::Chord &chord) -> Flag {
  if (chord.action != KEYS::TEXT) return ::gripped;
  return chord.code != ::SPACE && GRAPH::listening();
}

auto repeated(const VIEWS::Chord &chord) -> Flag {
  return chord.action == KEYS::TEXT && VIEWS::lasted();
}

}  // namespace

void SOUND::VIEWS::DECK::keys() {
  ::typing = VIEWS::lettered();
  ::gripped = VIEWS::leapt();
  if (::aside()) return;
  for (const ::Key &key : ::ROWS) {
    if (::spoken(key.chord) || !VIEWS::chorded(key.chord)) continue;
    if (!::repeated(key.chord)) key.act();
    return;
  }
}
