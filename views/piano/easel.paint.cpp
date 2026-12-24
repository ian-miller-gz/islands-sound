// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../score.hpp"
#include "../../text.hpp"
#include "piano.aim.hpp"
#include "piano.bench.hpp"
#include "piano.easel.hpp"
#include "piano.keys.hpp"
#include "piano.ledger.hpp"
#include "piano.notice.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace EASEL = SOUND::VIEWS::ROLL::EASEL;
using EASEL::Cell;

constexpr STRING::Hot ADRIFT = "piano.notice.outside";

Cell last;
Flag written = false;

void ledgered(const ROLL::Aim &aim, const Score &score) {
  VIEWS::ROLL::took(aim.stock);
  INVENTORY::score(aim.stock, score);
  HISTORY::wrote(
    EASEL::PAINTED, aim.stock, INVENTORY::held().stocks[aim.stock]);
}

void paint(GUI::Handle page, const Cell &fell) {
  if (Whole(fell.pitch) == NONE) return;
  const Whole span = ROLL::grained();
  const Whole at = Whole(fell.at) * span;
  const Cell cell = {fell.at, Integer(ROLL::degreed(Whole(fell.pitch), at))};
  const ROLL::Aim aim = ROLL::claimed(at);
  if (aim.stock == NONE) return EASEL::said(page, TEXT::get(::ADRIFT));
  const Whole into = ROLL::inside(aim, at);
  const Whole length =
    std::min(span * ROLL::bench().length, ROLL::room(aim, at));
  Score score = INVENTORY::held().stocks[aim.stock].score;
  const Flag corner = ::written && ::last.at == cell.at;
  if (corner && ::last.pitch == cell.pitch) return;
  const Whole old = corner ? EASEL::held(score, ::last, into, span) : NONE;
  if (old != NONE) SCORE::erase(score, old);
  if (length == 0 || EASEL::held(score, cell, into, length) != NONE) return;
  SCORE::write(
    score, {.pitch = Whole(cell.pitch),
            .at = into,
            .length = length,
            .velocity = ROLL::bench().loud / ROLL::FULL});
  ::ledgered(aim, score);
  ::last = cell;
  ::written = true;
  EASEL::said(page, "");
}

}  // namespace

void SOUND::VIEWS::ROLL::EASEL::said(GUI::Handle page, const String &text) {
  GUI::set(page, NOTICE, GUI::Text{text});
}

auto SOUND::VIEWS::ROLL::EASEL::celled(const GUI::SAC::STROKE::Cell &cell)
  -> Cell {
  if (papered())
    return paged(
      {(Float(cell.across) + HALF) * narrow(),
       (Float(cell.down) + HALF) * shallow()});
  const Whole span = grained();
  const SYSTEMS::Piece piece = SYSTEMS::cut(0, span).front();
  const GUI::Position point = {
    Float(cell.across) * (piece.to - piece.from),
    (Float(cell.down) + HALF) * STEP};
  const Integer pitch = Integer(SYSTEMS::pitched(point));
  if (cell.across < 0) return {cell.across, pitch};
  return {Integer(SYSTEMS::timed(point) / span), pitch};
}

auto SOUND::VIEWS::ROLL::EASEL::held(
  const Score &score, const Cell &cell, Whole at, Whole span) -> Whole {
  if (cell.pitch < 0) return NONE;
  return SCORE::covering(score, Whole(cell.pitch), at, span);
}

auto SOUND::VIEWS::ROLL::grained() -> Whole {
  return bench().snap > GRAIN ? bench().snap : GRAIN;
}

void SOUND::VIEWS::ROLL::begun(
  GUI::Handle page, const GUI::SAC::STROKE::Cell &cell) {
  ::written = false;
  EASEL::open(EASEL::celled(cell));
}

void SOUND::VIEWS::ROLL::painted(
  GUI::Handle page, const Vector<GUI::SAC::STROKE::Cell> &cells) {
  for (const GUI::SAC::STROKE::Cell &cell : cells)
    ::paint(page, EASEL::celled(cell));
}
