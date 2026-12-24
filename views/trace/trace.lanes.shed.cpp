// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.ask.hpp"
#include "../views.automate.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DOOMED = "trace.shed";
constexpr STRING::Hot HEAD = "ask.trace.shed.head",
                      NOTE = "ask.trace.shed.note";
constexpr STRING::Hot PLURAL = "ask.trace.shed.plural";
constexpr STRING::Hot DELETES = "ask.trace.shed.delete",
                      CANCELS = "ask.trace.shed.cancel";

struct Doomed {
  Whole lane = NONE;
  String root, name;
};

Doomed doomed;

}  // namespace

auto SOUND::VIEWS::TRACE::shed(Whole track, Whole lane) -> Flag {
  const ARRANGEMENT::TRACK::Lane &held =
    TIMELINE::held().tracks[track].lanes[lane];
  const Whole clips = held.clips.size();
  if (clips == 0) return COMMANDS::unlaned(track, lane);
  ::doomed = {lane, TIMELINE::held().tracks[track].root, held.name};
  VIEWS::ASK::raise(
    ::DOOMED, {TEXT::get(::HEAD),
               TEXT::fill(
                 ::NOTE, VIEWS::AUTOMATE::titled(track, lane), clips,
                 clips == 1 ? String() : TEXT::get(::PLURAL)),
               {::DELETES, ::CANCELS},
               true});
  return false;
}

void SOUND::VIEWS::TRACE::shedding() {
  if (VIEWS::ASK::taken(::DOOMED) != 0) return;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track) {
    const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[track].lanes;
    if (tracks[track].root != ::doomed.root || ::doomed.lane >= lanes.size())
      continue;
    if (lanes[::doomed.lane].name == ::doomed.name)
      COMMANDS::unlaned(track, ::doomed.lane);
    break;
  }
  ::doomed = {};
}
