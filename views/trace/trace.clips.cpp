// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <tuple>

#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.marks.hpp"
#include "../views.split.regions.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;
namespace LANE = SOUND::VIEWS::LANE;
using Lane = ARRANGEMENT::TRACK::Lane;

constexpr STRING::Hot COUNT = "clips {}";
constexpr STRING::Hot LINE = "clip {} {} {} {} {} bars {}{}";
constexpr STRING::Hot MARKED = " marked";
constexpr STRING::Hot UNMARKED = "";
constexpr STRING::Hot PLACE = "{}.{}";
constexpr Float UNBARRED = 0.0f;

auto lanes() -> const Vector<Lane> * {
  const Whole track = TRACE::attended();
  if (track == NONE) return nullptr;
  return &TIMELINE::held().tracks[track].lanes;
}

auto placed(const LANE::Clip &clip) -> String {
  const TRANSPORT::Place place =
    TRANSPORT::placed(TRANSPORT::pulsed(clip.at));
  return std::format(::PLACE, place.bar, place.beat);
}

auto bars(const LANE::Clip &clip) -> Float {
  const Whole opens = TRANSPORT::pulsed(clip.at);
  const Span bar = TRANSPORT::barred(opens);
  if (bar.to <= bar.from) return ::UNBARRED;
  return Float(TRANSPORT::pulsed(clip.at + clip.frames) - opens) /
         Float(bar.to - bar.from);
}

auto named(const LANE::Clip &clip) -> String {
  return TIMELINE::called(INVENTORY::held(), clip);
}

auto before(const TRACE::Clipped &one, const TRACE::Clipped &two) -> Flag {
  return std::tuple(!one.marked, one.lane, one.at, one.clip) <
         std::tuple(!two.marked, two.lane, two.at, two.clip);
}

auto marked(Whole lane) -> Flag {
  const LANE::Mark mark = LANE::marked();
  return mark.track == TRACE::attended() && mark.lane == lane;
}

}  // namespace

auto SOUND::VIEWS::TRACE::clipped() -> Vector<Clipped> {
  const SPLIT::Turn turn(SPLIT::turned());
  const Vector<Lane> *lanes = ::lanes();
  if (lanes == nullptr) return {};
  const LANE::Clip *scoped = LANE::GET::scoped();
  Vector<Clipped> rows;
  for (Whole lane = 0; lane < lanes->size(); ++lane)
    for (Whole clip = 0; clip < (*lanes)[lane].clips.size(); ++clip) {
      const LANE::Clip &one = (*lanes)[lane].clips[clip];
      rows.push_back(
        {clip, lane, (*lanes)[lane].kind, one.at, ::named(one), ::placed(one),
         ::bars(one), &one == scoped, ::marked(lane)});
    }
  std::ranges::stable_sort(rows, ::before);
  return rows;
}

void SOUND::VIEWS::TRACE::clips(SHELL::Session &session) {
  const Vector<Clipped> rows = clipped();
  session.print(std::format(::COUNT, rows.size()));
  for (const Clipped &row : rows)
    session.print(std::format(
      ::LINE, row.clip, row.lane, KIND::spoken(row.kind), row.name, row.place,
      row.bars, row.scoped ? ::MARKED : ::UNMARKED));
}
