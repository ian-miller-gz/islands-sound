// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../baton.hpp"
#include "../render.hpp"
#include "master.internal.hpp"

namespace {
using namespace SOUND;

struct Run {
  Vector<MASTER::Source> sources;
  Whole from = 0, frames = 0;
  Vector<Tempo> tempos;
  Vector<Vector<Float>> lanes;
  Flag whole = true;
};

Run run;
THREADS::Shared<Whole> made{0};
Baton finished{.back = THREADS::Signal{THREADS::EMPTY}, .given = false};
THREADS::Worker worker;
Flag stands = false;

auto walked(Whole at, Whole span) -> RENDER::Walk {
  RENDER::Walk walk = RENDER::walk(at, span, Span{});
  const Whole pulse = SCORE::pulsed(at, ::run.tempos);
  walk.tempo = SCORE::paced(::run.tempos, pulse);
  walk.beats = Float(pulse) / Float(PULSES);
  return walk;
}

void render(THREADS::Token token) {
  Whole at = ::run.from;
  for (Whole done = 0; ::run.whole && done < ::run.frames;
       done += RENDER::BLOCK) {
    if (token.stop_requested()) ::run.whole = false;
    if (!::run.whole) break;
    const Whole span = std::min<Whole>(RENDER::BLOCK, ::run.frames - done);
    const RENDER::Walk walk = ::walked(at, span);
    GRAPH::PLAN::adopt();
    ::run.whole = RENDER::block(walk, span);
    if (::run.whole) MASTER::gathered(::run.lanes, ::run.sources, done, span);
    at = RENDER::after(walk, span);
    ::made.store(done + span);
  }
  BATON::pass(::finished);
}

}  // namespace

auto SOUND::MASTER::JOB::begin(
  const Vector<Source> &sources, Whole from, Whole frames,
  const Vector<Tempo> &tempos) -> Flag {
  if (::stands || RENDER::VOICE::standing() || sources.empty()) return false;
  for (const Source &source : sources)
    if (GRAPH::at(source.node) == NONE) return false;
  GRAPH::purge();
  readied(from);
  ::run = {sources, from, frames, tempos, {}, true};
  ::made.store(0);
  RENDER::VOICE::lend(true);
  ::stands = true;
  ::worker = THREADS::Worker(::render);
  return true;
}

auto SOUND::MASTER::JOB::made() -> Whole { return ::made.load(); }

void SOUND::MASTER::JOB::cancel() {
  if (::stands) ::worker.request_stop();
}

auto SOUND::MASTER::JOB::ended(Vector<Vector<Float>> &lanes, Flag &whole)
  -> Flag {
  if (!::stands || !BATON::taken(::finished)) return false;
  ::worker.join();
  lanes = std::move(::run.lanes);
  whole = ::run.whole;
  ::run = {};
  RENDER::VOICE::lend(false);
  ::stands = false;
  return true;
}

void SOUND::MASTER::JOB::close() {
  if (!::stands) return;
  ::worker.request_stop();
  BATON::wait(::finished);
  ::worker.join();
  ::run = {};
  RENDER::VOICE::lend(false);
  ::stands = false;
}
