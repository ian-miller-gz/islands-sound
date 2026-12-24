// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../timeline.hpp"
#include "../views.attention.hpp"
#include "../views.warp.hpp"
#include "acts.internal.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"
#include "keys.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Copied;

struct Held {
  Whole document = NONE;
  Vector<Copied> clips;
};

Held carried;

auto gathered(const Vector<Whole> &rows) -> Vector<Copied> {
  const Vector<Box> &laid = VIEWS::ARRANGEMENT::boxes();
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<Copied> clips;
  for (const Whole row : rows) {
    if (row >= laid.size() || laid[row].track >= tracks.size()) continue;
    const Box &box = laid[row];
    const Vector<ARRANGEMENT::TRACK::LANE::Clip> &spans =
      TIMELINE::spans(box.track, box.lane);
    if (box.placement < spans.size())
      clips.push_back(
        {tracks[box.track].root, box.lane, box.kind, box.band,
         spans[box.placement]});
  }
  return clips;
}

auto phrased(STRING::Hot verb, Whole count) -> String {
  return std::format("{} {} clip{}", verb, count, count == 1 ? "" : "s");
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::picked(GUI::Handle) -> Whole {
  const Vector<Whole> rows = chosen();
  return rows.size() == 1 ? rows.front() : NONE;
}

auto SOUND::VIEWS::ARRANGEMENT::clipboard() -> const Vector<Copied> & {
  if (::carried.document != ATTENTION::cleared()) ::carried = {};
  return ::carried.clips;
}

void SOUND::VIEWS::ARRANGEMENT::copy(GUI::Handle) {
  const Vector<Copied> clips = ::gathered(chosen());
  if (!clips.empty()) ::carried = {ATTENTION::cleared(), clips};
}

void SOUND::VIEWS::ARRANGEMENT::cut(GUI::Handle page) {
  if (chosen().empty()) return;
  copy(page);
  lifted(chosen());
}

void SOUND::VIEWS::ARRANGEMENT::duplicate(GUI::Handle) {
  const Vector<Whole> rows = chosen();
  const Vector<Box> &laid = boxes();
  Whole opens = NONE, closes = 0;
  for (const Whole row : rows) {
    opens = std::min(opens, laid[row].at);
    closes = std::max(closes, laid[row].at + laid[row].frames);
  }
  Vector<Placement> landing;
  for (const Whole row : rows) {
    Box cut = laid[row];
    cut.at += closes - opens;
    if (cut.kind == KIND::NOTES)
      cut.frames = WARP::carried(laid[row].at, cut.frames, cut.at);
    landing.push_back({cut.track, cut.lane, NONE, clip(cut, laid[row])});
  }
  if (!landing.empty())
    lodged("clip", ::phrased("duplicate", landing.size()), landing, {});
}
