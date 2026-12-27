// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../history.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

constexpr STRING::Hot FAILED = "why.failed";
constexpr STRING::Hot LOST = "why.lost";

struct Work {
  DIAGNOSIS::Voice voice;
  String name;
  Vector<DIAGNOSIS::Probe> probes;
  Vector<Float> peaks;
  Whole moved = 0;
  Flag running = false, stood = false, due = false, whole = false;
};

Work work;
constexpr Whole PAIR = 2;

auto begun() -> Flag {
  const Span &span = ::work.voice.span;
  const Whole frames =
    std::clamp<Whole>(span.to - span.from, RENDER::BLOCK, DIAGNOSIS::LONGEST);
  const TIMELINE::DERIVE::Waited waited;
  RENDER::spool();
  return MASTER::JOB::begin(
    ::work.probes[::work.peaks.size()].sources, span.from, frames,
    TRANSPORT::held().tempos);
}

auto output(Whole node) -> Flag {
  const String clock = GRAPH::clock();
  return node == GRAPH::at(clock) || node == GRAPH::at(GRAPH::claimed(clock));
}

void ended() {
  if (std::exchange(::work.running, false) && ::work.due)
    RENDER::VOICE::claim();
}

auto weighed() -> Cause {
  const Vector<Float> &peaks = ::work.peaks;
  if (peaks.size() < ::PAIR) return {};
  if (peaks.size() == ::PAIR) {
    if (std::min(peaks[0], peaks[1]) > DIAGNOSIS::FAINTEST)
      return DIAGNOSIS::audible(
        ::work.whole ? String() : ::work.name, peaks[0], peaks[1],
        ::work.stood);
  } else if (peaks.back() <= DIAGNOSIS::FAINTEST) {
    const Whole node = ::work.probes[peaks.size() - 1].node;
    return DIAGNOSIS::silenced(DIAGNOSIS::held(node), ::work.voice);
  }
  if (peaks.size() < ::work.probes.size()) return {};
  return {.key = ::LOST, .said = {::work.name}};
}

}  // namespace

auto SOUND::DIAGNOSIS::measure(const Subject &subject, const Voice &voice)
  -> Cause {
  ::work = {.voice = voice, .name = about(), .probes = probed(subject, voice)};
  ::work.stood = RENDER::VOICE::standing();
  ::work.due = RENDER::VOICE::due();
  ::work.running = true;
  ::work.moved = HISTORY::counted();
  const Whole node = ::work.probes[0].node;
  ::work.whole = node != NONE && ::output(node);
  RENDER::VOICE::drop();
  if (::begun()) return {};
  ::ended();
  return {.key = ::FAILED, .said = {::work.name}};
}

auto SOUND::DIAGNOSIS::outrun() -> Flag {
  return ::work.running && ::work.moved != HISTORY::counted();
}

auto SOUND::DIAGNOSIS::measured(Cause &cause) -> Flag {
  Vector<Vector<Float>> lanes;
  Flag whole = false;
  if (!::work.running || !MASTER::JOB::ended(lanes, whole)) return false;
  ::work.peaks.push_back(loudest(lanes));
  if (whole) cause = ::weighed();
  if (whole && *cause.key == '\0' && ::begun()) return false;
  if (*cause.key == '\0') cause = {.key = ::FAILED, .said = {::work.name}};
  ::ended();
  return true;
}

void SOUND::DIAGNOSIS::abandon() {
  if (!::work.running) return;
  MASTER::JOB::close();
  ::ended();
}
