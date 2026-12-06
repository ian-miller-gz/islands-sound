// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../timeline.hpp"
#include "../views.internal.hpp"
#include "arrangement.internal.hpp"
#include "minimap.hpp"
#include "minimap.laid.hpp"

namespace {
using namespace SOUND;
namespace LAID = SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID;

VIEWS::Sided<LAID::Laid> kept;
VIEWS::Sided<Whole> written;

auto traces() -> Vector<LAID::Trace> {
  Vector<LAID::Trace> lines;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (const auto &lane : tracks[track].lanes)
      for (const ARRANGEMENT::TRACK::LANE::Clip &span : lane.clips)
        lines.push_back(
          {track, tracks[track].colour, VIEWS::ARRANGEMENT::across(span.at),
           VIEWS::ARRANGEMENT::across(span.frames)});
  return lines;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID::survey(Float deep) -> Laid {
  const String id = VIEWS::ARRANGEMENT::map();
  return {
    ::traces(), TIMELINE::held().tracks.size(), deep,
    GUI::NGA::GET::zoom(VIEWS::document(), id.c_str()).value};
}

auto SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID::moved(
  const Laid &now, Flag fresh) -> Flag {
  if (fresh) ::written() = 0;
  if (!fresh && now == ::kept()) return false;
  ::kept() = now;
  ::written() += 1;
  return true;
}

auto SOUND::VIEWS::ARRANGEMENT::MINIMAP::writes() -> Whole {
  return ::written();
}
