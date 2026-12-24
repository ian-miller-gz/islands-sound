// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.measure.hpp"

#include <utility>

#include "../control.hpp"
#include "../pace.hpp"
#include "../render.hpp"
#include "../transport.hpp"

namespace {
using namespace SOUND;
namespace MEASURE = SOUND::COMMANDS::MEASURE;
using MEASURE::End;

enum class Step { IDLE, OPENING, PLAYING };

constexpr Whole SETTLE = PACE::SECOND * 3 / 2, LIMIT = PACE::SECOND * 10;

Step step = Step::IDLE;
Whole began = 0;
MEASURE::Outcome last;

void finish(End end, Integer frames, Vector<Integer> delays = {}) {
  ::step = Step::IDLE;
  ::last = {::last.runs + 1, end, frames, std::move(delays)};
  CONTROL::PROBE::end();
}

auto due(Whole click) -> Whole {
  const Whole made = RENDER::PROBE::first() + click * PACE::CLICK::GAP;
  const Whole heard = RENDER::VOICE::heard(made);
  return heard == NONE ? NONE : PACE::count(CONTROL::intake(), heard);
}

void opened() {
  if (PACE::instant() < ::began + ::SETTLE) return;
  if (PACE::count(CONTROL::intake(), 0) == NONE) return;
  CONTROL::PROBE::begin();
  RENDER::PROBE::ask();
  ::step = Step::PLAYING;
}

void played() {
  if (RENDER::PROBE::first() == NONE) return;
  const Whole ends = ::due(PACE::CLICK::COUNT);
  if (ends == NONE || !CONTROL::PROBE::reaches(ends)) return;
  Vector<Whole> clicks;
  for (Whole click = 0; click < PACE::CLICK::COUNT; ++click)
    clicks.push_back(::due(click));
  Integer frames = 0;
  const Vector<Integer> delays = CONTROL::PROBE::late(clicks);
  const Flag even = PACE::CLICK::agreed(delays, frames);
  const End heard =
    delays.size() * 2 < clicks.size() ? End::SILENT : End::UNEVEN;
  ::finish(even ? End::HEARD : heard, frames, delays);
}

}  // namespace

void SOUND::COMMANDS::MEASURE::start() {
  if (running()) return;
  if (TRANSPORT::marker().playing) return ::finish(End::BUSY, 0);
  if (!RENDER::VOICE::standing()) return ::finish(End::MUTE, 0);
  ::began = PACE::instant();
  ::step = Step::OPENING;
}

auto SOUND::COMMANDS::MEASURE::running() -> Flag {
  return ::step != Step::IDLE;
}

auto SOUND::COMMANDS::MEASURE::outcome() -> const Outcome & { return ::last; }

void SOUND::COMMANDS::MEASURE::tend() {
  if (!running()) return;
  if (PACE::instant() > ::began + ::LIMIT) return ::finish(End::SILENT, 0);
  ::step == Step::OPENING ? ::opened() : ::played();
}
