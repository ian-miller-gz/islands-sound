// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../stage.hpp"
#include "../../timeline.hpp"
#include "../views.attention.hpp"
#include "../views.letters.hpp"
#include "../views.swatch.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
namespace LEVELS = SOUND::VIEWS::LEVELS;
using VIEWS::MIXER::Strip;

constexpr STRING::Hot TRACKS = "tracks.rows";
constexpr STRING::Hot GROUND = "strip", MARKED = "stripmark";
constexpr STRING::Hot REST = "icon", MUTED = "mutelit", SOLO = "sololit";
constexpr STRING::Hot CLEAN = "meterbed", CLIPPED = "meterclip";
constexpr GUI::Extent METER = {16.0f, 0.0f};

void dress(GUI::Handle page, const String &id, STRING::Hot style) {
  GUI::set(page, id.c_str(), GUI::Style{style});
}

void head(GUI::Handle page, const String &id, const Strip &strip) {
  const String name = id + ".name";
  if (GUI::GET::clicked(page, name.c_str()))
    GUI::set(VIEWS::WINDOWS::face(), ::TRACKS, GUI::Cursor{strip.track});
  const Flag marked = VIEWS::ATTENTION::attended() == strip.track;
  ::dress(page, id, marked ? ::MARKED : ::GROUND);
  ::dress(page, id + ".colour", VIEWS::swatch(strip.colour).c_str());
  VIEWS::LETTERS::fit(page, name.c_str(), strip.name);
}

void hush(GUI::Handle page, const String &id, Whole track) {
  const String mute = id + ".mute", solo = id + ".solo";
  if (GUI::GET::clicked(page, mute.c_str()))
    COMMANDS::muted(track, NONE, !TIMELINE::muted(track, NONE));
  if (GUI::GET::clicked(page, solo.c_str()))
    COMMANDS::soloed(track, NONE, GUI::GET::chorded(page).control);
  ::dress(page, mute, TIMELINE::muted(track, NONE) ? ::MUTED : ::REST);
  ::dress(page, solo, TIMELINE::soloed(track, NONE) ? ::SOLO : ::REST);
}

void metered(
  GUI::Handle page, const String &id, const Strip &strip, Float run) {
  const String clip = id + ".clip";
  if (GUI::GET::clicked(page, clip.c_str())) LEVELS::cleared(strip.root);
  const LEVELS::Meter &meter = LEVELS::meter(strip.root);
  const Flag over = meter.left.clipped || meter.right.clipped;
  ::dress(page, clip, over ? ::CLIPPED : ::CLEAN);
  LEVELS::BARS::draw(page, id + ".meter", {.size = {::METER.w, run}}, meter);
}

}  // namespace

void SOUND::VIEWS::MIXER::run(
  GUI::Handle page, const String &id, const Strip &strip, const Seat &seat) {
  ::head(page, id, strip);
  sends(page, id, strip, seat);
  ::hush(page, id, strip.track);
  const Address volume = LEVELS::address(strip.root, STAGE::VOLUME);
  LEVELS::cell(page, id + ".pan", LEVELS::address(strip.root, STAGE::PAN));
  LEVELS::cell(page, id + ".volume", volume, false);
  LEVELS::fader(
    page, {.cap = id + ".slot.cap", .run = seat.run, .typed = id + ".volume"},
    volume);
  ::metered(page, id, strip, seat.run);
}
