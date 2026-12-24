// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../graph.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.await.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;
namespace TAIL = COMMANDS::TAIL;

constexpr STRING::Hot NAME = "await.export";
constexpr STRING::Hot AWAITS = "export.told.awaiting";
constexpr STRING::Hot READS = "export.told.reading";

struct Batch {
  Vector<String> paths;
  COMMANDS::EXPORTS::Form form;
  Whole track = 0, room = 0, frames = 0;
  Flag bounded = false, waiting = false, opened = false;
  COMMANDS::EXPORTS::Tally tally;
  COMMANDS::EXPORTS::Paper paper;
  Flag running = false, stood = false, cancelled = false;
};

Batch batch;
String line;

void refused(STRING::Hot why) {
  COMMANDS::EXPORTS::refuse(::batch.tally, ::batch.track, why);
}

auto begun() -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Span span = COMMANDS::EXPORTS::spanned(::batch.form);
  ::batch.frames = span.to > span.from ? span.to - span.from : 0;
  if (::batch.frames == 0) return ::refused(COMMANDS::EXPORTS::BARE), false;
  ::batch.paper = COMMANDS::EXPORTS::posed(
    ::batch.track, ::batch.paths[::batch.track], ::batch.form);
  TIMELINE::DERIVE::Waited(), RENDER::spool();
  if (MASTER::JOB::begin(
        COMMANDS::leaving(tracks[::batch.track].root), span.from,
        ::batch.frames + TAIL::room(::batch.room, ::batch.bounded),
        TRANSPORT::held().tempos))
    return true;
  return ::refused(COMMANDS::EXPORTS::UNMADE), false;
}

void alone(const Vector<TIMELINE::Placed> &clips) {
  if (::batch.form.range != COMMANDS::EXPORTS::CLIPS) return;
  TIMELINE::alone(clips);
  GRAPH::owe();
}

void ended() {
  if (::batch.opened) ::alone({});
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

void stood(const Vector<TIMELINE::Placed> &) {
  ::batch.waiting = false;
  ::batch.stood = ::batch.stood || RENDER::VOICE::standing();
  RENDER::VOICE::drop();
  if (!std::exchange(::batch.opened, true)) ::alone(::batch.form.clips);
  ::advanced();
}

auto dropped(Whole) -> Flag {
  ::batch.waiting = false;
  ::batch.cancelled = true;
  ::ended();
  return false;
}

void awaited() {
  if (::batch.cancelled) return ::ended();
  ::batch.waiting = true;
  COMMANDS::AWAIT::ask(
    {.name = ::NAME,
     .clips = COMMANDS::AWAIT::song(::batch.form.clips),
     .run = ::stood,
     .dropped = ::dropped,
     .sounding = false,
     .complete = true});
}

void next() {
  ++::batch.track;
  ::batch.room = 0;
  ::awaited();
}

auto landed(Flag wait) -> Flag {
  COMMANDS::Export told;
  if (!COMMANDS::EXPORTS::PAPER::ended(told, wait)) return false;
  if (!::batch.cancelled || told.refusal.empty())
    COMMANDS::EXPORTS::add(::batch.tally, ::batch.track, told);
  return true;
}

}  // namespace

auto SOUND::COMMANDS::EXPORTS::begin(
  const Vector<String> &paths, const Form &form) -> Flag {
  if (::batch.running || RENDER::VOICE::lent()) return false;
  ::batch = {.paths = paths, .form = form, .running = true};
  ::batch.bounded = bounded(form);
  ::awaited();
  return true;
}

auto SOUND::COMMANDS::EXPORTS::running() -> Flag { return ::batch.running; }

void SOUND::COMMANDS::EXPORTS::tend() {
  Vector<Vector<Float>> lanes;
  Flag whole = false;
  if (!::batch.running) return;
  if (PAPER::standing()) return ::landed(false) ? ::next() : void();
  if (!MASTER::JOB::ended(lanes, whole)) return;
  if (!whole && !::batch.cancelled) ::refused(COMMANDS::EXPORTS::UNMADE);
  if (
    whole &&
    !TAIL::rung(lanes, ::batch.frames, ::batch.room, ::batch.bounded)) {
    ++::batch.room;
    return ::awaited();
  }
  if (!whole || ::batch.cancelled) return ::next();
  PAPER::begin(::batch.paper, std::move(lanes));
}

void SOUND::COMMANDS::EXPORTS::cancel(Flag wait) {
  if (!::batch.running) return;
  if (::batch.waiting) return AWAIT::cancel();
  ::batch.cancelled = true;
  MASTER::JOB::cancel();
  PAPER::cancel();
  if (!wait) return;
  MASTER::JOB::close();
  ::landed(true);
  ::ended();
}

auto SOUND::COMMANDS::EXPORTS::progress() -> String {
  if (!::batch.running) return {};
  if (::batch.waiting)
    return TEXT::get(TIMELINE::READING::pending() == 0 ? ::AWAITS : ::READS);
  return said(
    ::batch.track, MASTER::JOB::made(),
    ::batch.frames + TAIL::room(::batch.room, ::batch.bounded));
}

auto SOUND::COMMANDS::EXPORTS::told() -> String { return ::line; }
