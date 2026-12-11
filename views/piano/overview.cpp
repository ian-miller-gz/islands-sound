// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../transport.hpp"
#include "piano.internal.hpp"
#include "piano.rows.get.hpp"

namespace {
using namespace SOUND;

constexpr Float ORIGIN = 0.0f;

auto folded(Float lane, Float deep) -> Float {
  return std::max(lane, ::ORIGIN) / deep;
}

}  // namespace

namespace {
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

auto spread(Whole from, Whole to) -> Float {
  Float wide = ::ORIGIN;
  for (const SYSTEMS::Piece &piece : SYSTEMS::cut(from, to))
    wide += piece.to - piece.from;
  return wide;
}

auto placed(Whole frames) -> Float {
  return ::spread(0, SOUND::VIEWS::ROLL::opened(frames));
}

}  // namespace

auto SOUND::VIEWS::ROLL::overview() -> VIEWS::Overview {
  Overview read;
  read.placed = ::placed;
  read.reach = TRANSPORT::barred(0).to;
  const ROWS::Ladder &ladder = ROWS::GET::ladder();
  const Float deep = ladder.deep();
  for (const Pip &note : plates()) {
    read.reach = std::max(read.reach, note.at + note.length);
    const Float lane = ladder.lane(note.pitch, note.at);
    read.dashes.push_back(
      {::spread(0, note.at), ::spread(note.at, note.at + note.length),
       ::folded(lane, deep)});
  }
  return read;
}
