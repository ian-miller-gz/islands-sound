// SPDX-License-Identifier: AGPL-3.0-or-later
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

auto outtakes(Whole track, Whole lane) -> Vector<Clip> * {
  Vector<ARRANGEMENT::Track> &tracks = TIMELINE::standing().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return nullptr;
  return &tracks[track].lanes[lane].outtakes;
}

auto same(const Clip &one, const Clip &two) -> Flag {
  return one.stock == two.stock && one.at == two.at && one.from == two.from &&
         one.frames == two.frames;
}

}  // namespace

void SOUND::TIMELINE::spare(Whole track, Whole lane, const Clip &clip) {
  if (Vector<Clip> *held = ::outtakes(track, lane); held != nullptr)
    held->push_back(clip);
}

void SOUND::TIMELINE::unspare(Whole track, Whole lane, const Clip &clip) {
  Vector<Clip> *held = ::outtakes(track, lane);
  if (held == nullptr) return;
  for (Whole at = held->size(); at > 0; --at)
    if (::same((*held)[at - 1], clip))
      return (void)held->erase(held->begin() + Integer(at - 1));
}
