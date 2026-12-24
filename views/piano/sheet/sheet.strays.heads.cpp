// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../piano.heads.hpp"
#include "sheet.ink.hpp"
#include "sheet.page.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float REACH = 3.5f;

auto staff(Integer seat) -> Whole {
  const Vector<SHEET::Stave> &staves = SHEET::GET::sheet().staves;
  const Integer gap = SHEET::MIDDLE + SHEET::APART / 2;
  return staves.size() > 1 && seat >= gap ? 1 : 0;
}

void stemmed(const INK::Hand &hand, Integer seat, Float middle, Whole ink) {
  const Integer top = hand.sheet.staves[::staff(seat)].top;
  const Flag down = seat <= top + SHEET::SPAN / 2;
  const Float reach = ::REACH * ROLL::SPACE, y = INK::down(hand.row, seat);
  const Float wide = INK::thin(ROLL::WEIGHTS::STEM, hand.size);
  const Float aside = SHEET::RATIO::STEM * ROLL::SPACE * (down ? -1.0f : 1.0f);
  hand.page.blocks.push_back(
    {middle + aside - ROLL::HALF * wide, down ? y : y - reach, wide, reach,
     ink});
}

void joined(INK::Page &page, INK::Page &own, Float size) {
  INK::sized(own, size);
  std::ranges::move(own.glyphs, std::back_inserter(page.glyphs));
  std::ranges::move(own.blocks, std::back_inserter(page.blocks));
}

auto shaped(const ROLL::Pip &pip) -> STRING::Hot {
  if (SHEET::GET::sheet().source.drums) return ROLL::headed(pip.pitch);
  return pip.length >= 2 * PULSES ? ROLL::HOLLOW : ROLL::PLAIN;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::floated(
  INK::Page &page, const Pip &pip, GUI::Position at, Whole ink) {
  const Sheet &sheet = GET::sheet();
  const Row &row = sheet.rows[SYSTEMS::GET::held(at.y)];
  const Row own = INK::own(row);
  INK::Page drawn;
  const INK::Hand hand = {sheet, own, drawn, row.size};
  const Float down = (at.y - row.top) / (STEP * row.size);
  const Integer seat = CEILING + Integer(std::floor(down));
  const Float middle = at.x / row.size, y = INK::down(own, seat);
  drawn.glyphs.push_back(INK::set(::shaped(pip), INK::PLAINLY, middle, y, ink));
  INK::ledgers(hand, ::staff(seat), seat, middle, ink);
  if (!sheet.source.drums && pip.length < STEMLESS)
    ::stemmed(hand, seat, middle, ink);
  ::joined(page, drawn, row.size);
}
