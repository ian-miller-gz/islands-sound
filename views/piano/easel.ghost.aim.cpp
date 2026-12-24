// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include <island/gui/nga.hpp>

#include "piano.bench.hpp"
#include "piano.easel.hpp"
#include "piano.keys.hpp"
#include "piano.pips.hpp"

auto SOUND::VIEWS::ROLL::EASEL::asked(GUI::Handle page, const String &board)
  -> GUI::NGA::Ask {
  const GUI::NGA::Ask rested = GUI::NGA::GET::hovered(page, board.c_str());
  if (!rested.board.empty()) return rested;
  return GUI::NGA::GET::stroked(page, board.c_str());
}

auto SOUND::VIEWS::ROLL::EASEL::penned(const GUI::NGA::Ask &at) -> Pip {
  const Whole span = grained();
  const SYSTEMS::Piece piece = SYSTEMS::cut(0, span).front();
  const Float wide = papered() ? narrow() : piece.to - piece.from;
  const Cell fell = celled(
    {Integer(std::floor(at.x / wide)), Integer(std::floor(at.y / shallow()))});
  if (fell.at < 0 || Whole(fell.pitch) == NONE) return {};
  const Whole pulse = Whole(fell.at) * span;
  return {
    NONE, NONE, degreed(Whole(fell.pitch), pulse), pulse,
    span * bench().length};
}
