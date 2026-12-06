// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;
namespace TAIL = COMMANDS::TAIL;

struct Batch {
  Vector<String> paths;
  Whole track = 0, room = 0, frames = 0;
  COMMANDS::EXPORTS::Tally tally;
  Flag running = false, stood = false, cancelled = false;
};

Batch batch;
String line;

void refused(const String &why) {
  COMMANDS::EXPORTS::refuse(::batch.tally, ::batch.track, why);
}

auto begun() -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Span span = COMMANDS::spanned();
  ::batch.frames = span.to > span.from ? span.to - span.from : 0;
  if (::batch.frames == 0) return ::refused("nothing placed"), false;
  TIMELINE::DERIVE::Waited(), RENDER::spool();
  if (MASTER::JOB::begin(
        COMMANDS::leaving(tracks[::batch.track].root), span.from,
        ::batch.frames + TAIL::room(::batch.room), TRANSPORT::held().tempos))
    return true;
  return ::refused("graph not rendered"), false;
}

void ended() {
  if (::batch.stood) RENDER::VOICE::claim();
  ::batch.running = false;
  ::line = COMMANDS::EXPORTS::said(::batch.tally, ::batch.cancelled);
}

void advanced() {
  const Whole tracks =
    std::min(TIMELINE::held().tracks.size(), ::batch.paths.size());
  for (; !::batch.cancelled && ::batch.track < tracks; ++::batch.track)
    if (!::batch.paths[::batch.track].empty() && ::begun()) return;
  ::ended();
}

}  // namespace

auto SOUND::COMMANDS::EXPORTS::begin(const Vector<String> &paths) -> Flag {
  if (::batch.running || RENDER::VOICE::lent()) return false;
  ::batch = {.paths = paths, .running = true};
  ::batch.stood = RENDER::VOICE::standing();
  RENDER::VOICE::drop();
  ::advanced();
  return true;
}

auto SOUND::COMMANDS::EXPORTS::running() -> Flag { return ::batch.running; }

void SOUND::COMMANDS::EXPORTS::tend() {
  Vector<Vector<Float>> lanes;
  Flag whole = false;
  if (!::batch.running || !MASTER::JOB::ended(lanes, whole)) return;
  if (!whole && !::batch.cancelled) ::refused("graph not rendered");
  if (whole && !TAIL::rung(lanes, ::batch.frames, ::batch.room)) {
    ++::batch.room;
    return ::advanced();
  }
  if (whole)
    file(::batch.tally, ::batch.track, ::batch.paths[::batch.track], lanes);
  ++::batch.track;
  ::batch.room = 0;
  ::advanced();
}

void SOUND::COMMANDS::EXPORTS::cancel(Flag wait) {
  if (!::batch.running) return;
  ::batch.cancelled = true;
  MASTER::JOB::cancel();
  if (!wait) return;
  MASTER::JOB::close();
  ::ended();
}

auto SOUND::COMMANDS::EXPORTS::progress() -> String {
  if (!::batch.running) return {};
  return said(
    ::batch.track, MASTER::JOB::made(),
    ::batch.frames + TAIL::room(::batch.room));
}

auto SOUND::COMMANDS::EXPORTS::told() -> String { return ::line; }
