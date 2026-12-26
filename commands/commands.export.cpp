// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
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
#include "commands.counted.hpp"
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

}  // namespace

auto SOUND::COMMANDS::EXPORTS::posed(
  Whole track, const String &path, const Form &form) -> Paper {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  const String where = path.empty() ? ::named(held) : path;
  return {
    .path = where,
    .part = INVENTORY::part(where),
    .form = form,
    .last = held.root == GRAPH::claimed(GRAPH::clock())};
}

auto SOUND::COMMANDS::EXPORTS::written(
  const Paper &paper, Vector<Vector<Float>> &lanes, Flag (*halted)())
  -> Export {
  namespace fs = std::filesystem;
  INVENTORY::RIFF::rated(lanes, paper.form.rate);
  const Whole softened = paper.last ? MASTER::soften(lanes) : 0;
  std::error_code slip, gone;
  const fs::path folder = fs::path(paper.path).parent_path();
  fs::create_directories(folder, slip);
  INVENTORY::swept(folder.generic_string());
  slip = {};
  const Flag whole = INVENTORY::RIFF::write(
    paper.part, paper.form.rate, lanes, paper.form.depth, halted);
  if (whole) fs::rename(paper.part, paper.path, slip);
  if (!whole || slip) {
    fs::remove(paper.part, gone);
    return {.refusal = std::format("{} would not take the file", paper.path)};
  }
  return {
    .path = paper.path,
    .frames = lanes.empty() ? 0 : Whole(lanes[0].size()),
    .clipped = paper.form.depth == EXACT ? 0 : INVENTORY::RIFF::clipped(lanes),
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
  GRAPH::purge();
  RENDER::spool();
  const Flag whole = bounced(leaving(tracks[track].root), span, lanes);
  if (stood) RENDER::VOICE::claim();
  if (!whole) return {.refusal = "graph not rendered"};
  return EXPORTS::written(EXPORTS::posed(track, path, {}), lanes);
}

void SOUND::COMMANDS::exporting(SHELL::Session &session) {
  if (session.arguments.size() < 2)
    return session.print("export <track> [path]");
  const Whole track = counted(session.arguments[1]);
  const Export made = COMMANDS::exported(
    track, session.arguments.size() > 2 ? session.arguments[2] : String());
  if (!made.refusal.empty())
    return session.print(std::format("export refused: {}", made.refusal));
  session.print(
    std::format(
      "exported {} {} {} frames {}", track, TIMELINE::held().tracks[track].name,
      made.frames, made.path));
  if (made.silent) session.print("export silent: nothing sounded in the file");
  if (const Whole resting = RENDER::resting(); resting != 0)
    session.print(std::format("export muted: {} tracks left out", resting));
  if (made.softened != 0)
    session.print(
      std::format(
        "export limited: {} samples over -1 dB softened", made.softened));
  if (made.clipped != 0)
    session.print(
      std::format("export clipped: {} samples over full scale", made.clipped));
}

auto SOUND::COMMANDS::EXPORTS::resting() -> Whole { return RENDER::resting(); }
