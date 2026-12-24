// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.modes.hpp"
#include "piano.notes.hpp"
#include "piano.overview.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float ORIGIN = 0.0f;
constexpr Whole SPARE = 3;

VIEWS::Sided<ROLL::OVERVIEW::Drawn> kept;

auto lined(Whole pulses) -> Float {
  Float wide = ::ORIGIN;
  for (const SYSTEMS::Piece &piece : SYSTEMS::cut(0, pulses))
    wide += piece.to - piece.from;
  return wide;
}

struct Depth {
  Whole high = 0, low = ROLL::HIGHEST;
  auto of(const ROLL::Pip &pip) const -> Float {
    if (!ROLL::papered())
      return std::max(ROLL::ROWS::lane(pip.pitch, pip.at), ::ORIGIN) /
             ROLL::ROWS::deep();
    const Whole top = std::min(high + ::SPARE, ROLL::HIGHEST);
    const Whole foot = low > ::SPARE ? low - ::SPARE : 0;
    return Float(top - pip.pitch) / Float(top - foot);
  }
};

auto measured(const Vector<ROLL::Pip> &pips) -> Depth {
  Depth depth;
  for (const ROLL::Pip &pip : pips) {
    depth.high = std::max(depth.high, pip.pitch);
    depth.low = std::min(depth.low, pip.pitch);
  }
  return depth;
}

}  // namespace

auto SOUND::VIEWS::ROLL::OVERVIEW::pulsed(Whole pulses) -> Float {
  if (ROLL::papered()) return Float(pulses) / Float(ROLL::GRAIN);
  return ::lined(pulses);
}

auto SOUND::VIEWS::ROLL::OVERVIEW::drawn() -> const Drawn & {
  Drawn &held = ::kept();
  if (held.turn == ROLL::GET::turn()) return held;
  held = {ROLL::GET::turn(), 0, {}};
  const Vector<ROLL::Pip> &notes = ROLL::plates();
  const ::Depth depth = ::measured(notes);
  for (const ROLL::Pip &note : notes) {
    held.reach = std::max(held.reach, note.at + note.length);
    held.dashes.push_back(
      {pulsed(note.at), pulsed(note.length), depth.of(note)});
  }
  return held;
}
