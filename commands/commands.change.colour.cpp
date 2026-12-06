// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../timeline.hpp"
#include "../views.hpp"
#include "commands.colour.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

auto counted(const String &token) -> Whole {
  Whole value = NONE;
  const char *end = token.data() + token.size();
  const std::from_chars_result read = std::from_chars(token.data(), end, value);
  return read.ec == std::errc() && read.ptr == end ? value : NONE;
}

auto worn(Whole track) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return track < tracks.size() ? tracks[track].colour : NONE;
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::coloured(const Change &change) -> String {
  const Whole colour = ::worn(::counted(change.at));
  return colour == NONE ? String() : std::format("{}", colour);
}

auto SOUND::COMMANDS::CHANGE::coloured(
  const Change &change, const String &value) -> Flag {
  return TIMELINE::colour(::counted(change.at), ::counted(value));
}

auto SOUND::COMMANDS::coloured(Whole track, Whole colour) -> Flag {
  if (colour >= ARRANGEMENT::TRACK::COLOUR::COUNT) return false;
  return kept(
    {.word = HISTORY::WORD::COLOUR,
     .at = std::format("{}", track),
     .now = std::format("{}", colour)});
}

void SOUND::COMMANDS::colour(SHELL::Session &session) {
  if (session.arguments.size() < 2) return session.print("colour <track> [n]");
  const Whole track = ::counted(session.arguments[1]);
  if (track >= TIMELINE::held().tracks.size())
    return session.print("colour refused: no track");
  if (
    session.arguments.size() > 2 &&
    !coloured(track, ::counted(session.arguments[2])))
    return session.print("colour refused: no colour");
  const Whole colour = ::worn(track);
  session.print(
    std::format("colour {} {} {}", track, colour, VIEWS::swatch(colour)));
}
