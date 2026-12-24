// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../text.hpp"
#include "piano.acts.hpp"
#include "piano.bench.hpp"
#include "piano.hands.hpp"
#include "piano.ledger.hpp"
#include "piano.notice.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot QUANTIZED = "quantize";
constexpr STRING::Hot ENDED = "quantize ends";
constexpr STRING::Hot RESTED = "piano.notice.gridded";
constexpr STRING::Hot COVERED = "piano.notice.quantize.covered";

auto counted(const Vector<ROLL::Pip> &pips) -> Whole {
  const Inventory &pool = INVENTORY::held();
  Vector<Whole> stocks;
  Whole count = 0;
  for (const ROLL::Pip &pip : pips) {
    if (std::ranges::find(stocks, pip.stock) != stocks.end()) continue;
    stocks.push_back(pip.stock);
    count += pool.stocks[pip.stock].score.notes.size();
  }
  return count;
}

auto gridded(const ROLL::Pip &pip, Whole grid) -> Integer {
  const Integer by =
    Integer((pip.at + grid / 2) / grid * grid) - Integer(pip.at);
  if (ROLL::HANDS::walled({pip}, by) == by) return by;
  return ROLL::HANDS::walled({pip}, by - Integer(grid));
}

auto closed(const ROLL::Pip &pip, Whole grid) -> Whole {
  const Whole end = (pip.at + pip.length + grid / 2) / grid * grid;
  const Whole least = (pip.at / grid + 1) * grid;
  return ROLL::HANDS::bounded(pip, std::max(end, least) - pip.at);
}

auto ended(const ROLL::Pip &pip, Whole grid) -> Flag {
  if (pip.stock >= INVENTORY::held().stocks.size()) return false;
  Score score = INVENTORY::held().stocks[pip.stock].score;
  const Whole length = ::closed(pip, grid);
  if (length == pip.length || !SCORE::stretch(score, pip.index, length))
    return false;
  if (score.notes[pip.index].length == pip.length) return false;
  VIEWS::ROLL::took(pip.stock);
  INVENTORY::score(pip.stock, score);
  HISTORY::wrote(::ENDED, pip.stock, INVENTORY::held().stocks[pip.stock]);
  return true;
}

}  // namespace

void SOUND::VIEWS::ROLL::ended(GUI::Handle page) {
  const Whole grid = bench().snap;
  if (grid == 0) return;
  Whole moved = 0;
  HISTORY::begin();
  for (const Pip &pip : once(seated(page))) moved += ::ended(pip, grid) ? 1 : 0;
  HISTORY::end();
  said(moved == 0 ? TEXT::get(::RESTED) : String());
}

void SOUND::VIEWS::ROLL::quantized(GUI::Handle page) {
  const Whole grid = bench().snap;
  const Vector<Pip> pips = once(seated(page));
  if (grid == 0 || pips.empty()) return;
  Vector<Landing> landings;
  for (const Pip &pip : pips) {
    const Integer by = ::gridded(pip, grid);
    if (by != 0)
      landings.push_back({pip, Whole(Integer(pip.at) + by), pip.pitch});
  }
  const Whole before = ::counted(pips);
  if (!landings.empty()) landed(landings, ::QUANTIZED);
  const Whole lost = before - ::counted(pips);
  said(lost == 0 ? String() : TEXT::fill(::COVERED, lost));
}
