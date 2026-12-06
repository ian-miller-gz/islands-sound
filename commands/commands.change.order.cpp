// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../control.hpp"
#include "../timeline.hpp"
#include "../views.hpp"
#include "commands.hush.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

auto counted(const String &token) -> Whole {
  Whole value = NONE;
  const char *end = token.data() + token.size();
  const std::from_chars_result read = std::from_chars(token.data(), end, value);
  return read.ec == std::errc() && read.ptr == end ? value : NONE;
}

auto rooted(const String &root) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    if (tracks[track].root == root) return track;
  return NONE;
}

auto carried(Whole track, Whole from, Whole to) -> Whole {
  if (track == NONE) return NONE;
  if (track == from) return to;
  if (from < track && track <= to) return track - 1;
  if (to <= track && track < from) return track + 1;
  return track;
}

void attended(Whole from, Whole to) {
  for (Whole slot = 0; slot < VIEWS::ATTENTION::SLOTS; ++slot) {
    VIEWS::ATTENTION::Slot &one = VIEWS::ATTENTION::get(slot);
    one.track = ::carried(one.track, from, to);
    one.mark.track = ::carried(one.mark.track, from, to);
  }
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::ordered(const Change &change) -> String {
  const Whole track = ::rooted(change.at);
  return track == NONE ? String() : std::format("{}", track);
}

auto SOUND::COMMANDS::CHANGE::ordered(const Change &change, const String &value)
  -> Flag {
  const Whole from = ::rooted(change.at), to = ::counted(value);
  if (!TIMELINE::reorder(from, to)) return false;
  CONTROL::carry(from, to);
  ::attended(from, to);
  return true;
}

auto SOUND::COMMANDS::ordered(Whole from, Whole to) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (from >= tracks.size() || to >= tracks.size() || from == to) return false;
  if (tracks[from].root.empty()) return false;
  return kept(
    {.word = HISTORY::WORD::ORDER,
     .at = tracks[from].root,
     .now = std::format("{}", to)},
    std::format("track {} from {} to {}", tracks[from].name, from, to));
}

void SOUND::COMMANDS::order(SHELL::Session &session) {
  if (session.arguments.size() < 3) return session.print("order <track> <row>");
  const Whole from = ::counted(session.arguments[1]);
  const Whole to = ::counted(session.arguments[2]);
  if (!ordered(from, to))
    return session.print("order refused: no track, no row");
  session.print(tracked(to));
}
