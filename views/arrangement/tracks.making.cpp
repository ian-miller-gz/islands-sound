// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../../commands.hpp"
#include "../../history.hpp"
#include "../../timeline.hpp"
#include "bands.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "track";

Flag making = false;
String born;
Whole window = 0;

auto fresh() -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole count = 0;
  for (const ARRANGEMENT::Track &track : tracks) count += track.bus ? 0 : 1;
  return VIEWS::TRACKS::unique(std::format("{}{}", ::STEM, count + 1), NONE);
}

}  // namespace

void SOUND::VIEWS::TRACKS::make(GUI::Handle page) {
  settled();
  HISTORY::begin();
  ::making = true;
  const Whole track = COMMANDS::track(::fresh(), true);
  if (track == NONE) return settled();
  ::born = TIMELINE::held().tracks[track].root;
  GUI::set(page, ROWS, GUI::Rows{track + 1});
  GUI::set(page, ROWS, GUI::Cursor{track});
  ARRANGEMENT::reveal(track);
  edit(track);
}

auto SOUND::VIEWS::TRACKS::making() -> Flag { return ::making; }

void SOUND::VIEWS::TRACKS::settled() {
  if (std::exchange(::making, false)) HISTORY::end();
}

void SOUND::VIEWS::TRACKS::settled(const String &root) {
  if (root != ::born) settled();
}

void SOUND::VIEWS::TRACKS::steadied(GUI::Handle page) {
  const Whole was = std::exchange(::window, GUI::GET::window(page, ROWS));
  if (::window < was)
    GUI::set(page, ROWS, GUI::Cursor{GUI::GET::cursor(page, ROWS)});
}
