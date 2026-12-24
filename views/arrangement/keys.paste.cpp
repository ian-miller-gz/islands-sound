// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../inventory.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.ask.hpp"
#include "../views.warp.hpp"
#include "arrangement.internal.hpp"
#include "grips.internal.hpp"
#include "keys.internal.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Copied;
using VIEWS::ARRANGEMENT::Row;

constexpr Whole HALVED = 2;
constexpr STRING::Hot REFUSED = "told.paste.refused";

auto fits(const Row &row, const Copied &clip) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return row.track < tracks.size() &&
         row.lane < tracks[row.track].lanes.size() &&
         tracks[row.track].lanes[row.lane].kind == clip.kind;
}

auto marked(const Vector<Copied> &clips, const VIEWS::LANE::Mark &mark)
  -> Vector<Row> {
  const Whole base = VIEWS::ARRANGEMENT::banded(mark.track, mark.lane);
  if (mark.lane == NONE || base == NONE) return {};
  Whole top = NONE;
  for (const Copied &clip : clips) top = std::min(top, clip.band);
  Vector<Row> seats;
  for (const Copied &clip : clips) {
    seats.push_back(VIEWS::ARRANGEMENT::seated(base + clip.band - top));
    if (!::fits(seats.back(), clip)) return {};
  }
  return seats;
}

auto origin(const Vector<Copied> &clips) -> Vector<Row> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<Row> seats;
  for (const Copied &clip : clips) {
    const auto stands = std::ranges::find(
      tracks, clip.root, [](const auto &one) { return one.root; });
    seats.push_back({Whole(stands - tracks.begin()), clip.lane, 0});
    if (!::fits(seats.back(), clip)) return {};
  }
  return seats;
}

auto landing(Whole frames) -> Whole {
  const Whole at = TRANSPORT::marker().position;
  const Span view = VIEWS::ARRANGEMENT::seen();
  if (view.to <= view.from) return at;
  if (at >= view.from && at < view.to) return at;
  const Whole centre = (view.from + view.to) / ::HALVED;
  const Whole half = frames / ::HALVED;
  const Whole west = centre > half ? centre - half : 0;
  return VIEWS::ARRANGEMENT::gridded() ? VIEWS::ARRANGEMENT::runged(west)
                                       : west;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::pasted(const Vector<Row> &seats, Whole at)
  -> Flag {
  const Vector<Copied> &clips = clipboard();
  if (clips.empty() || seats.size() != clips.size()) return false;
  Whole opens = NONE;
  for (const Copied &clip : clips) opens = std::min(opens, clip.span.at);
  Vector<Placement> landing;
  for (Whole one = 0; one < clips.size(); ++one) {
    SOUND::ARRANGEMENT::TRACK::LANE::Clip span = clips[one].span;
    if (span.stock >= INVENTORY::held().stocks.size()) return false;
    const Whole landed = at + (span.at - opens);
    if (clips[one].kind == KIND::NOTES)
      span.frames = WARP::carried(span.at, span.frames, landed);
    span.at = landed;
    landing.push_back({seats[one].track, seats[one].lane, NONE, span});
  }
  const Whole count = landing.size();
  lodged(
    "clip", std::format("paste {} clip{}", count, count == 1 ? "" : "s"),
    landing, {});
  return true;
}

void SOUND::VIEWS::ARRANGEMENT::paste(GUI::Handle) {
  const Vector<Copied> &clips = clipboard();
  if (clips.empty()) return;
  Whole opens = NONE, closes = 0;
  for (const Copied &clip : clips) {
    opens = std::min(opens, clip.span.at);
    closes = std::max(closes, clip.span.at + clip.span.frames);
  }
  Vector<Row> seats = ::marked(clips, LANE::marked());
  if (seats.empty()) seats = ::origin(clips);
  if (seats.empty()) return TOLD::say(TEXT::get(::REFUSED));
  pasted(seats, ::landing(closes - opens));
}
