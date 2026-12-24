// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ROLLING = "why.rolling";
constexpr STRING::Hot LENT = "why.lent";

DIAGNOSIS::Subject subject;
DIAGNOSIS::Cause cause;
Flag measuring = false;

auto standing(const DIAGNOSIS::Subject &asked) -> Flag {
  if (!asked.node.empty()) return GRAPH::at(asked.node) != NONE;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (asked.track >= tracks.size()) return false;
  if (asked.lane == NONE) return true;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[asked.track].lanes;
  if (asked.lane >= lanes.size()) return false;
  return asked.placement == NONE ||
         asked.placement < lanes[asked.lane].clips.size();
}

auto heard(const DIAGNOSIS::Voice &voice) -> DIAGNOSIS::Cause {
  if (TRANSPORT::marker().playing)
    return {.key = ::ROLLING, .said = {DIAGNOSIS::about()}, .rolling = true};
  if (RENDER::VOICE::lent())
    return {.key = ::LENT, .said = {DIAGNOSIS::about()}};
  if (DIAGNOSIS::wait(COMMANDS::AWAIT::song())) return {};
  return DIAGNOSIS::measure(::subject, voice);
}

}  // namespace

void SOUND::DIAGNOSIS::ask(const Subject &asked) {
  close();
  if (!::standing(asked)) return;
  ::subject = asked;
  Voice voice;
  ::cause = judged(::subject, voice);
  if (awaited())
    ::cause = {};
  else if (*::cause.key == '\0')
    ::cause = ::heard(voice);
  ::measuring = *::cause.key == '\0';
}

void SOUND::DIAGNOSIS::ask() { ask(Subject(::subject)); }

auto SOUND::DIAGNOSIS::running() -> Flag { return ::measuring; }

auto SOUND::DIAGNOSIS::found() -> const Cause & { return ::cause; }

auto SOUND::DIAGNOSIS::about() -> String {
  const Subject &on = ::subject;
  if (!::standing(on)) return {};
  if (!on.node.empty()) return named(held(GRAPH::at(on.node)));
  if (on.lane == NONE) return named(on.track);
  if (on.placement == NONE)
    return TIMELINE::held().tracks[on.track].lanes[on.lane].name.empty()
             ? named(on.track)
             : named(on.track, on.lane);
  const ARRANGEMENT::Track &track = TIMELINE::held().tracks[on.track];
  return TIMELINE::called(
    INVENTORY::held(), track.lanes[on.lane].clips[on.placement]);
}

void SOUND::DIAGNOSIS::tend() {
  if (::measuring && outrun()) return ask();
  if (::measuring) ::measuring = !measured(::cause);
}

void SOUND::DIAGNOSIS::close() {
  leave();
  abandon();
  ::measuring = false;
  ::cause = {};
}
