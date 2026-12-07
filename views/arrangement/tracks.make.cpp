// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../timeline.hpp"
#include "../views.ask.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MAKE = "tracks.make";
constexpr STRING::Hot STEM = "track";
constexpr STRING::Hot DOOMED = "tracks.shed";
constexpr STRING::Hot HEAD = "ask.shed.head", NOTE = "ask.shed.note";
constexpr STRING::Hot DELETES = "ask.shed.delete", CANCELS = "ask.shed.cancel";
constexpr STRING::Hot PLURAL = "ask.shed.plural";

struct Doomed {
  Whole track = NONE;
  String root;
};

Doomed doomed;

auto fresh() -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole count = 0;
  for (const ARRANGEMENT::Track &track : tracks) count += track.bus ? 0 : 1;
  return VIEWS::TRACKS::unique(std::format("{}{}", ::STEM, count + 1), NONE);
}

auto laden(Whole track) -> Whole {
  Whole clips = 0;
  for (const ARRANGEMENT::TRACK::Lane &lane :
       TIMELINE::held().tracks[track].lanes)
    clips += lane.clips.size();
  return clips;
}

void dropped() {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole track = ::doomed.track;
  for (Whole at = 0; at < tracks.size() && !::doomed.root.empty(); ++at)
    if (tracks[at].root == ::doomed.root) track = at;
  if (track < tracks.size() && tracks[track].root == ::doomed.root)
    COMMANDS::dropped(track);
  ::doomed = {};
}

}  // namespace

auto SOUND::VIEWS::TRACKS::unique(const String &name, Whole self) -> String {
  Vector<String> names;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    names.push_back(track.name);
  return VIEWS::unique(names, name, self);
}

auto SOUND::VIEWS::TRACKS::master(Whole track) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Whole clock = GRAPH::at(GRAPH::clock());
  if (track >= tracks.size() || clock == NONE) return false;
  const String &root = tracks[track].root;
  return !root.empty() && GRAPH::held().nodes[clock].claim == root;
}

void SOUND::VIEWS::TRACKS::shed(Whole track) {
  if (master(track)) return;
  const Whole clips = ::laden(track);
  if (clips == 0) {
    COMMANDS::dropped(track);
    return;
  }
  ::doomed = {track, TIMELINE::held().tracks[track].root};
  VIEWS::ASK::raise(
    ::DOOMED, {TEXT::get(::HEAD),
               TEXT::fill(
                 ::NOTE, TIMELINE::held().tracks[track].name, clips,
                 clips == 1 ? String() : TEXT::get(::PLURAL)),
               {TEXT::get(::DELETES), TEXT::get(::CANCELS)},
               true});
}

void SOUND::VIEWS::TRACKS::made(GUI::Handle page) {
  if (VIEWS::ASK::taken(::DOOMED) == 0) ::dropped();
  if (!GUI::GET::clicked(page, ::MAKE)) return;
  const Whole track = COMMANDS::track(::fresh(), true);
  if (track == NONE) return;
  GUI::set(page, ROWS, GUI::Cursor{track});
  edit(track);
}
