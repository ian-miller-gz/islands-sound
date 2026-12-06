// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <format>

#include "../graph.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../master.hpp"
#include "../render.hpp"
#include "../score.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot HOME = "exports";
constexpr STRING::Hot UNNAMED = "unnamed";
constexpr STRING::Hot SUFFIX = ".wav";

auto named(const ARRANGEMENT::Track &track) -> String {
  const String session = SESSION::held().name;
  return std::format(
    "{}/{}.{}{}", ::HOME, session.empty() ? String(::UNNAMED) : session,
    track.name, ::SUFFIX);
}

auto counted(const String &word) -> Whole {
  return std::strtoul(word.c_str(), nullptr, 10);
}

}  // namespace

auto SOUND::COMMANDS::filed(
  Whole track, const String &path, Vector<Vector<Float>> &lanes) -> Export {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return {.refusal = "no such track"};
  const Flag last = tracks[track].root == GRAPH::claimed(GRAPH::clock());
  const Whole softened = last ? MASTER::soften(lanes) : 0;
  const String where = path.empty() ? ::named(tracks[track]) : path;
  std::error_code error;
  std::filesystem::create_directories(
    std::filesystem::path(where).parent_path(), error);
  if (!INVENTORY::RIFF::write(where, RATE, lanes))
    return {.refusal = std::format("{} would not take the file", where)};
  return {
    .path = where,
    .frames = lanes.empty() ? 0 : Whole(lanes[0].size()),
    .clipped = INVENTORY::RIFF::clipped(lanes),
    .silent = INVENTORY::RIFF::silent(lanes),
    .softened = softened};
}

auto SOUND::COMMANDS::exported(Whole track, const String &path) -> Export {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return {.refusal = "no such track"};
  if (RENDER::VOICE::lent()) return {.refusal = "an export is running"};
  const Span span = spanned();
  if (span.to <= span.from) return {.refusal = "nothing placed"};
  Vector<Vector<Float>> lanes;
  const TIMELINE::DERIVE::Waited waited;
  const Flag stood = RENDER::VOICE::standing();
  RENDER::VOICE::drop();
  RENDER::spool();
  const Flag whole = bounced(leaving(tracks[track].root), span, lanes);
  if (stood) RENDER::VOICE::claim();
  if (!whole) return {.refusal = "graph not rendered"};
  return filed(track, path, lanes);
}

void SOUND::COMMANDS::exporting(SHELL::Session &session) {
  if (session.arguments.size() < 2)
    return session.print("export <track> [path]");
  const Whole track = ::counted(session.arguments[1]);
  const Export made = COMMANDS::exported(
    track, session.arguments.size() > 2 ? session.arguments[2] : String());
  if (!made.refusal.empty())
    return session.print(std::format("export refused: {}", made.refusal));
  session.print(std::format(
    "exported {} {} {} frames {}", track, TIMELINE::held().tracks[track].name,
    made.frames, made.path));
  if (made.silent)
    session.print("export silent: nothing sounded in the file");
  if (const Whole resting = RENDER::resting(); resting != 0)
    session.print(std::format("export muted: {} tracks left out", resting));
  if (made.softened != 0)
    session.print(std::format(
      "export limited: {} samples over -1 dB softened", made.softened));
  if (made.clipped != 0)
    session.print(std::format(
      "export clipped: {} samples over full scale", made.clipped));
}

auto SOUND::COMMANDS::EXPORTS::resting() -> Whole { return RENDER::resting(); }
