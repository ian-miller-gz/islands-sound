// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include <algorithm>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../score.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.ledger.hpp"
#include "piano.loose.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;
using GUI::SAC::CARRY::Drop;

constexpr STRING::Hot MOVED = "move";

struct Fall {
  Whole stock = NONE;
  Vector<SCORE::Landing> landings;
};

auto row(const Drop &landing) -> Whole {
  return GUI::SAC::SEAT::row(String(landing.id), VIEWS::ROLL::board().c_str());
}

auto grouped(Vector<::Fall> &falls, Whole stock) -> Vector<SCORE::Landing> & {
  for (::Fall &fall : falls)
    if (fall.stock == stock) return fall.landings;
  falls.push_back({stock, {}});
  return falls.back().landings;
}

auto handed(const Vector<Drop> &landings, const HANDS::Hold &hold)
  -> const Drop * {
  if (hold.row == NONE) return nullptr;
  for (const Drop &landing : landings)
    if (::row(landing) == hold.row) return &landing;
  return nullptr;
}

void fell(
  Vector<::Fall> &falls, Vector<VIEWS::ROLL::Fallen> &fallen,
  const HANDS::Hold &hold, const HANDS::Shift &shift, const Drop &landing) {
  VIEWS::ROLL::Pip pip;
  if (!HANDS::carried(hold, ::row(landing), pip)) return;
  const Whole landed = HANDS::moved(pip.at, shift.at);
  const Whole pitch = HANDS::raised(pip, shift.rows, landed);
  if (pip.stock == NONE) return fallen.push_back({pip.index, landed, pitch});
  if (pip.stock >= INVENTORY::held().stocks.size()) return;
  if (pip.index >= INVENTORY::held().stocks[pip.stock].score.notes.size())
    return;
  const Integer crossing =
    ::row(landing) == hold.row
      ? hold.crossing
      : Integer(INVENTORY::held().stocks[pip.stock].score.notes[pip.index].at) -
          Integer(pip.at);
  Vector<SCORE::Landing> &set = ::grouped(falls, pip.stock);
  if (std::ranges::find(set, pip.index, &SCORE::Landing::index) != set.end())
    return;
  set.push_back({pip.index, HANDS::moved(landed, crossing), pitch});
}

void wrote(const ::Fall &fall) {
  Score score = INVENTORY::held().stocks[fall.stock].score;
  const Vector<Whole> landed = SCORE::land(score, fall.landings);
  if (landed.empty()) return;
  VIEWS::ROLL::took(fall.stock);
  INVENTORY::score(fall.stock, score);
  HISTORY::wrote(::MOVED, fall.stock, INVENTORY::held().stocks[fall.stock]);
  for (const Whole index : landed)
    if (index != NONE) VIEWS::ROLL::follow({{fall.stock, index}});
}

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::drop(GUI::Handle page) {
  const Vector<Drop> landings = GUI::SAC::CARRY::GET::dropped(page);
  if (landings.empty()) return;
  const Hold hold = GET::hold();
  release();
  const Drop *hand = ::handed(landings, hold);
  if (hand == nullptr) return;
  const Shift shift = HANDS::shift(landings, hold, *hand);
  Vector<::Fall> falls;
  Vector<Fallen> fallen;
  ::fell(falls, fallen, hold, shift, *hand);
  for (const Drop &landing : landings)
    if (&landing != hand) ::fell(falls, fallen, hold, shift, landing);
  if (shift.at == 0 && shift.rows == 0 && fallen.empty()) return;
  HISTORY::begin();
  for (const ::Fall &fall : falls) ::wrote(fall);
  follow(land(page, fallen));
  HISTORY::end();
}
