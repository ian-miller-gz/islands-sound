// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../score.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

struct Piece {
  Whole placement = NONE;
  Clip span;
  Whole offset = 0, held = 0;
};

auto pieced(const Vector<Clip> &clips, Vector<Whole> rows, Whole kind)
  -> Vector<::Piece> {
  std::sort(rows.begin(), rows.end(), [&](Whole one, Whole two) {
    return clips[one].at < clips[two].at;
  });
  const Flag noted = kind == KIND::NOTES;
  const Whole first = clips[rows.front()].at;
  Vector<::Piece> pieces;
  for (const Whole row : rows) {
    const Clip &span = clips[row];
    const Whole opens =
      noted ? TRANSPORT::pulsed(span.at) - TRANSPORT::pulsed(first)
            : span.at - first;
    const Whole held = noted ? TRANSPORT::pulsed(span.at + span.frames) -
                                 TRANSPORT::pulsed(span.at)
                             : span.frames;
    pieces.push_back({row, span, opens, held});
  }
  return pieces;
}

auto lasting(const Vector<::Piece> &pieces) -> Whole {
  Whole until = 0;
  for (const ::Piece &piece : pieces)
    until = std::max(until, piece.offset + piece.held);
  return until;
}

auto crossed(const Vector<::Piece> &pieces) -> Flag {
  for (Whole at = 1; at < pieces.size(); ++at)
    if (pieces[at].offset < pieces[at - 1].offset + pieces[at - 1].held)
      return true;
  return false;
}

template <typename Row, typename Put>
void sounded(const ::Piece &piece, Whole cycle, Row row, Put put) {
  if (cycle == 0 && row.at < piece.span.from) return;
  Whole elapsed = cycle == 0 ? row.at - piece.span.from
                             : TIMELINE::opened(row.at, piece.span.from, cycle);
  for (; elapsed < piece.held; elapsed += cycle) {
    row.at = piece.offset + elapsed;
    put(row, piece.held - elapsed);
    if (cycle == 0) return;
  }
}

auto cycled(const ::Piece &piece, const Inventory &pool) -> Whole {
  return INVENTORY::length(pool.stocks[piece.span.stock]);
}

void scored(Whole stock, const Vector<::Piece> &pieces, const Inventory &pool) {
  Score score;
  for (const ::Piece &piece : pieces)
    for (const Note &note : pool.stocks[piece.span.stock].score.notes)
      ::sounded(piece, ::cycled(piece, pool), note, [&](Note one, Whole left) {
        one.length = std::min(one.length, left);
        score.notes.push_back(one);
      });
  std::ranges::sort(score.notes, {}, &Note::at);
  INVENTORY::score(stock, score);
}

void taken(Whole stock, const Vector<::Piece> &pieces, const Inventory &pool) {
  const Whole frames = ::lasting(pieces);
  const Flag over = ::crossed(pieces);
  Vector<Clip> spans;
  for (const ::Piece &piece : pieces) spans.push_back(piece.span);
  if (!over) spans.front().in = spans.back().out = {};
  const TIMELINE::DERIVE::Waited waited;
  Vector<Vector<Float>> lanes;
  for (Whole one = 0; one < pieces.size(); ++one) {
    const Vector<Vector<Float>> heard = TIMELINE::sounded(pool, spans, one);
    if (lanes.size() < heard.size()) lanes.resize(heard.size());
    for (Vector<Float> &lane : lanes) lane.resize(frames, 0.0f);
    for (Whole lane = 0; lane < heard.size(); ++lane)
      for (Whole at = 0; at < heard[lane].size(); ++at)
        lanes[lane][pieces[one].offset + at] += heard[lane][at];
  }
  INVENTORY::take(stock, std::move(lanes));
}

void curved(Whole stock, const Vector<::Piece> &pieces, const Inventory &pool) {
  INVENTORY::aim(stock, pool.stocks[pieces.front().span.stock].curve.address);
  for (const ::Piece &piece : pieces)
    for (const Point &point : pool.stocks[piece.span.stock].curve.points)
      ::sounded(piece, ::cycled(piece, pool), point, [&](Point one, Whole) {
        INVENTORY::plot(stock, one);
      });
}

void turned(Whole stock, const Vector<::Piece> &pieces, const Inventory &pool) {
  for (const ::Piece &piece : pieces) {
    const Whole cycle = ::cycled(piece, pool);
    for (const Turn &turn : pool.stocks[piece.span.stock].turns)
      ::sounded(piece, cycle, turn, [&](Turn one, Whole) {
        INVENTORY::turn(stock, one);
      });
    for (const Choice &choice : pool.stocks[piece.span.stock].choices)
      ::sounded(piece, cycle, choice, [&](Choice one, Whole) {
        INVENTORY::choose(stock, one);
      });
  }
}

auto composed(const Vector<::Piece> &pieces, Whole kind) -> Whole {
  const Inventory &pool = INVENTORY::held();
  const Whole stock =
    INVENTORY::add(pool.stocks[pieces.front().span.stock].name, kind);
  if (stock == NONE) return NONE;
  if (kind == KIND::NOTES)
    ::scored(stock, pieces, INVENTORY::held());
  else if (kind == KIND::AUDIO)
    ::taken(stock, pieces, INVENTORY::held());
  else if (kind == KIND::LOGIC)
    ::curved(stock, pieces, INVENTORY::held());
  else
    ::turned(stock, pieces, INVENTORY::held());
  INVENTORY::length(stock, ::lasting(pieces));
  return stock;
}

auto spanning(Whole stock, const Vector<::Piece> &pieces) -> Clip {
  const Flag over = ::crossed(pieces);
  Clip joined = pieces.front().span;
  joined.stock = stock;
  joined.from = 0;
  if (over) joined.in = {};
  joined.out = over ? Clip{}.out : pieces.back().span.out;
  joined.ratio = Clip{}.ratio;
  joined.cents = 0;
  joined.tunes.clear();
  Whole until = 0;
  for (const ::Piece &piece : pieces)
    until = std::max(until, piece.span.at + piece.span.frames);
  joined.frames = until - joined.at;
  return joined;
}

void stripped(
  Whole track, Whole lane, const Vector<Whole> &rows,
  const Vector<Clip> &clips) {
  Vector<Placement> lifted;
  for (const Whole row : rows) lifted.push_back({track, lane, row, clips[row]});
  for (Whole back = rows.size(); back > 0; --back)
    TIMELINE::lift(track, lane, rows[back - 1]);
  HISTORY::record({.act = "join", .verb = Edit::REMOVED, .placements = lifted});
}

}  // namespace

auto SOUND::COMMANDS::joined(Whole track, Whole lane, Vector<Whole> rows)
  -> Whole {
  std::sort(rows.begin(), rows.end());
  rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (
    rows.size() < 2 || track >= tracks.size() ||
    lane >= tracks[track].lanes.size())
    return NONE;
  const ARRANGEMENT::TRACK::Lane &held = tracks[track].lanes[lane];
  if (rows.back() >= held.clips.size()) return NONE;
  const Vector<::Piece> pieces = ::pieced(held.clips, rows, held.kind);
  const Whole stock = ::composed(pieces, held.kind);
  if (stock == NONE) return NONE;
  const Clip joined = ::spanning(stock, pieces);
  HISTORY::begin();
  HISTORY::said(std::format("join {} clips", rows.size()));
  ::stripped(track, lane, rows, held.clips);
  const Whole placement =
    TIMELINE::place(INVENTORY::held(), track, lane, joined);
  HISTORY::record(
    {.act = "join", .placements = {{track, lane, placement, joined}}});
  HISTORY::end();
  return placement;
}

void SOUND::COMMANDS::join(SHELL::Session &session) {
  if (session.arguments.size() < 5)
    return session.print("join <track> <lane> <placement> <placement> ...");
  const Whole track = counted(session.arguments[1]);
  const Whole lane = counted(session.arguments[2]);
  Vector<Whole> rows;
  for (Whole at = 3; at < session.arguments.size(); ++at)
    rows.push_back(counted(session.arguments[at]));
  const Whole placement = COMMANDS::joined(track, lane, rows);
  if (placement == NONE)
    return session.print("join refused: two lane placements minimum");
  const Clip &span =
    TIMELINE::held().tracks[track].lanes[lane].clips[placement];
  session.print(
    std::format(
      "joined {} {} placement {} stock {} at {} for {}", track, lane, placement,
      span.stock, span.at, span.frames));
}
