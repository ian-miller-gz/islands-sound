// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../../transport.hpp"
#include "../piano.places.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

auto stood(Whole pitch, Whole at) -> Integer {
  const SHEET::Sheet &sheet = SHEET::GET::sheet();
  const Whole split = sheet.bars[SHEET::barring(at)].split;
  return SHEET::stood(sheet.staves, TRANSPORT::keyed(at), pitch, split).seat;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::LADDER::lane(Whole pitch, Whole at) -> Float {
  const Integer seat = ::stood(pitch, at);
  if (seat == STAFF::NOWHERE) return ROWS::OFF;
  return Float(seat - CEILING) * STEP;
}

auto SOUND::VIEWS::ROLL::SHEET::LADDER::pitch(Float y, Whole at) -> Whole {
  const Integer row = Integer(std::floor(y / STEP + HALF));
  const Integer seat = std::clamp(row + CEILING, CEILING, FLOOR);
  const Sheet &sheet = GET::sheet();
  if (sheet.source.drums)
    return STAFF::pitch(Float(seat - STAFF::top()) * STEP, at);
  return sounded(sheet.staves, TRANSPORT::keyed(at), seat);
}

auto SOUND::VIEWS::ROLL::SHEET::LADDER::deep() -> Float {
  return Float(FLOOR - CEILING + 1) * STEP;
}

auto SOUND::VIEWS::ROLL::SHEET::struck(Integer seat, Whole at) -> Whole {
  for (const Pip &pip : pips())
    if (at >= pip.at && at < pip.at + pip.length)
      if (::stood(pip.pitch, pip.at) == seat) return pip.pitch;
  return NONE;
}
