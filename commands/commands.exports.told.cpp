// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../timeline.hpp"
#include "commands.export.hpp"

void SOUND::COMMANDS::EXPORTS::refuse(
  Tally &tally, Whole track, const String &why) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  tally.refusals += std::format(
    ", {}: {}", track < tracks.size() ? tracks[track].name : String(), why);
}

void SOUND::COMMANDS::EXPORTS::file(
  Tally &tally, Whole track, const String &path,
  Vector<Vector<Float>> &lanes) {
  const Export told = filed(track, path, lanes);
  tally.clipped += told.clipped;
  tally.silent += told.silent ? 1 : 0;
  tally.softened += told.softened;
  if (told.refusal.empty())
    ++tally.made;
  else
    refuse(tally, track, told.refusal);
}

auto SOUND::COMMANDS::EXPORTS::said(const Tally &tally, Flag cancelled)
  -> String {
  String line = std::format(
    "{}written {}{}", cancelled ? "cancelled, " : "", tally.made,
    tally.refusals);
  if (tally.silent != 0) line += std::format(", {} silent", tally.silent);
  if (const Whole hushed = resting(); hushed != 0)
    line += std::format(", {} muted left out", hushed);
  if (tally.softened != 0)
    line += std::format(", {} samples limited", tally.softened);
  if (tally.clipped != 0)
    line += std::format(", {} samples clipped", tally.clipped);
  return line;
}

auto SOUND::COMMANDS::EXPORTS::said(Whole track, Whole made, Whole asked)
  -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return std::format(
    "exporting {} {}%", track < tracks.size() ? tracks[track].name : String(),
    asked == 0 ? 0 : made * CENT / asked);
}
