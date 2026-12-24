// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../views.attention.hpp"
#include "../views.dropped.hpp"
#include "acts.internal.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;
namespace ARRANGEMENT = VIEWS::ARRANGEMENT;

auto inside(const GUI::Position &at) -> Flag {
  const String board = ARRANGEMENT::board();
  const GUI::Position corner =
    GUI::GET::origin(VIEWS::document(), board.c_str());
  const GUI::Extent size = GUI::GET::measured(VIEWS::document(), board.c_str());
  return at.x >= corner.x && at.x < corner.x + size.w && at.y >= corner.y &&
         at.y < corner.y + size.h;
}

auto landing(Float across) -> Whole {
  if (across < 0.0f || ARRANGEMENT::gutter(across))
    return TRANSPORT::marker().position;
  const Whole at = ARRANGEMENT::framed(across);
  const Flag lined = ARRANGEMENT::gridded() && !VIEWS::DROPPED::loose();
  return lined ? ARRANGEMENT::runged(at) : at;
}

auto audible(const ARRANGEMENT::Row &row) -> Whole {
  const Vector<SOUND::ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[row.track].lanes;
  const Flag own =
    row.lane < lanes.size() && lanes[row.lane].kind == KIND::AUDIO;
  return own ? row.lane : NONE;
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::dropped() {
  if (DROPPED::files().empty() || !::inside(DROPPED::at())) return;
  const GUI::Position at = aboard(DROPPED::at());
  const Row under = row(at.y);
  const Whole landed = ::landing(at.x);
  if (under.track >= TIMELINE::held().tracks.size())
    return DROPPED::land({.track = ATTENTION::attended(), .at = landed});
  DROPPED::land({under.track, ::audible(under), landed});
}
