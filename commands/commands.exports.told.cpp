// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../text.hpp"
#include "../timeline.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MADE = "export.told.made";
constexpr STRING::Hot CANCELLED = "export.told.cancelled";
constexpr STRING::Hot UNWRITTEN = "export.told.unwritten";
constexpr STRING::Hot REFUSED = "export.told.refused";
constexpr STRING::Hot SILENT = "export.told.silent";
constexpr STRING::Hot MUTED = "export.told.muted";
constexpr STRING::Hot LIMITED = "export.told.limited";
constexpr STRING::Hot CLIPPED = "export.told.clipped";
constexpr STRING::Hot RUNNING = "export.told.running";
constexpr STRING::Hot JOIN = ", ";

auto named(Whole track) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return track < tracks.size() ? tracks[track].name : String();
}

auto counted(STRING::Hot key, Whole count) -> String {
  return count == 0 ? String() : ::JOIN + TEXT::fill(key, count);
}

}  // namespace

void SOUND::COMMANDS::EXPORTS::refuse(
  Tally &tally, Whole track, STRING::Hot why) {
  tally.refusals +=
    ::JOIN + TEXT::fill(::REFUSED, ::named(track), TEXT::get(why));
}

void SOUND::COMMANDS::EXPORTS::add(
  Tally &tally, Whole track, const Export &told) {
  tally.clipped += told.clipped;
  tally.silent += told.silent ? 1 : 0;
  tally.softened += told.softened;
  if (told.refusal.empty())
    ++tally.made;
  else
    refuse(tally, track, ::UNWRITTEN);
}

auto SOUND::COMMANDS::EXPORTS::said(const Tally &tally, Flag cancelled)
  -> String {
  return TEXT::fill(cancelled ? ::CANCELLED : ::MADE, tally.made) +
         tally.refusals + ::counted(::SILENT, tally.silent) +
         ::counted(::MUTED, resting()) + ::counted(::LIMITED, tally.softened) +
         ::counted(::CLIPPED, tally.clipped);
}

auto SOUND::COMMANDS::EXPORTS::said(Whole track, Whole made, Whole asked)
  -> String {
  return TEXT::fill(
    ::RUNNING, ::named(track), asked == 0 ? 0 : made * CENT / asked);
}
