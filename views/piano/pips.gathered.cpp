// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>

#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.ends.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
using VIEWS::LANE::Clip;

struct Ground {
  Whole track = NONE, lane = NONE, stirred = 0, lasting = 0;
  Vector<Clip> clips;
  Vector<Tempo> tempos;
};

struct Gathered {
  Ground ground;
  Vector<ROLL::Pip> pips, repeats;
  Whole made = 0;
};

VIEWS::Sided<Gathered> kept;
Whole made = 0;

auto spanned(const VIEWS::LANE::Mark &mark) -> const Vector<Clip> & {
  static const Vector<Clip> none;
  const auto &tracks = TIMELINE::held().tracks;
  if (mark.track >= tracks.size()) return none;
  const auto &lanes = tracks[mark.track].lanes;
  return mark.lane < lanes.size() ? lanes[mark.lane].clips : none;
}

auto stirred(const Vector<Clip> &clips) -> Whole {
  Whole sum = 0;
  for (const Clip &clip : clips) sum += INVENTORY::stirred(clip.stock);
  return sum;
}

auto lasting(const Vector<Clip> &clips) -> Whole {
  Whole sum = 0;
  for (const Clip &clip : clips) sum += VIEWS::ENDS::length(clip.stock);
  return sum;
}

auto placed(const Clip &one, const Clip &two) -> Flag {
  return std::tie(one.stock, one.at, one.from, one.frames) ==
         std::tie(two.stock, two.at, two.from, two.frames);
}

auto paced(const Tempo &one, const Tempo &two) -> Flag {
  return one.at == two.at && one.tempo == two.tempo;
}

auto stands(
  const Ground &ground, const VIEWS::LANE::Mark &mark,
  const Vector<Clip> &clips) -> Flag {
  return ground.track == mark.track && ground.lane == mark.lane &&
         ground.stirred == ::stirred(clips) &&
         ground.lasting == ::lasting(clips) &&
         std::ranges::equal(ground.clips, clips, ::placed) &&
         std::ranges::equal(ground.tempos, TRANSPORT::held().tempos, ::paced);
}

auto held() -> const Gathered & {
  Gathered &one = ::kept();
  const VIEWS::LANE::Mark mark = VIEWS::LANE::edited(KIND::NOTES);
  const Vector<Clip> &clips = ::spanned(mark);
  if (one.made != 0 && ::stands(one.ground, mark, clips)) return one;
  one.ground = {mark.track,       mark.lane, ::stirred(clips),
                ::lasting(clips), clips,     TRANSPORT::held().tempos};
  one.pips.clear();
  one.repeats.clear();
  for (const Clip &clip : clips) {
    ROLL::gathered(clip, mark.track, one.pips);
    ROLL::echoed(clip, mark.track, one.repeats);
  }
  one.made = ++::made;
  return one;
}

}  // namespace

auto SOUND::VIEWS::ROLL::pips() -> const Vector<Pip> & { return ::held().pips; }

auto SOUND::VIEWS::ROLL::repeated() -> const Vector<Pip> & {
  return ::held().repeats;
}

auto SOUND::VIEWS::ROLL::GET::gathering() -> Whole { return ::held().made; }
