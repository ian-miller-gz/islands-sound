// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../timeline.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot REST = "icon";
constexpr STRING::Hot MUTED = "mutelit";
constexpr STRING::Hot SOLO = "sololit";

}  // namespace

void SOUND::VIEWS::TRACKS::hush(
  GUI::Handle page, const Hushed &doors, Whole track, Whole lane) {
  if (GUI::GET::clicked(page, doors.mute.c_str()))
    COMMANDS::muted(track, lane, !TIMELINE::muted(track, lane));
  if (GUI::GET::clicked(page, doors.solo.c_str()))
    COMMANDS::soloed(track, lane, GUI::GET::chorded(page).control);
  GUI::set(
    page, doors.mute.c_str(),
    GUI::Style{TIMELINE::muted(track, lane) ? ::MUTED : ::REST});
  GUI::set(
    page, doors.solo.c_str(),
    GUI::Style{TIMELINE::soloed(track, lane) ? ::SOLO : ::REST});
}
