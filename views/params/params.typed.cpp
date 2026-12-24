// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../rig/rig.typed.hpp"
#include "params.listen.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
using VIEWS::RACK::Row;
using VIEWS::RACK::Standing;

struct Open {
  Row whose;
  String seat;
};
VIEWS::Sided<Open> begun;

void opened(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) {
  const String dial = cell + "." + VIEWS::RACK::DIALLED;
  if (!VIEWS::RIG::typing(page, dial)) return;
  if (::begun().seat != dial) ::begun().whose = row;
  ::begun().seat = dial;
  const String cut = VIEWS::RACK::fitted(page, cell, standing);
  VIEWS::RIG::open(page, dial, standing.said, cut);
}

auto untouched(
  GUI::Handle page, const String &cell, const String &run,
  const Standing &standing) -> Flag {
  return run == standing.said ||
         run == VIEWS::RACK::fitted(page, cell, standing);
}

auto seated(GUI::Handle page, const VIEWS::RACK::Plan &plan) -> String {
  const auto found = std::ranges::find_if(plan.rows, [](const Row &row) {
    return CONTROL::same(row, ::begun().whose);
  });
  if (found == plan.rows.end()) return {};
  const String cell =
    VIEWS::RACK::celled(page, plan, Whole(found - plan.rows.begin()));
  return cell.empty() ? cell : cell + "." + VIEWS::RACK::DIALLED;
}

}  // namespace

void SOUND::VIEWS::RACK::follow(GUI::Handle page, const Plan &plan) {
  if (::begun().seat.empty() || !RIG::typing(page, ::begun().seat)) return;
  const String dial = ::seated(page, plan);
  if (dial == ::begun().seat) return;
  const String run = GUI::GET::text(page, ::begun().seat.c_str());
  const GUI::Caret caret = GUI::GET::caret(page, ::begun().seat.c_str());
  GUI::edit(page, dial.c_str());
  ::begun().seat = dial;
  if (dial.empty()) return;
  GUI::set(page, dial.c_str(), GUI::Text{run});
  GUI::set(page, dial.c_str(), caret);
}

void SOUND::VIEWS::RACK::closed(GUI::Handle page) {
  if (!::begun().seat.empty() && !RIG::typing(page, ::begun().seat))
    ::begun().seat.clear();
}

auto SOUND::VIEWS::RACK::typed(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) -> Flag {
  const String dial = cell + "." + DIALLED;
  ::opened(page, cell, row, standing);
  if (!GUI::GET::committed(page, dial.c_str())) return false;
  const String run = GUI::GET::text(page, dial.c_str());
  if (::begun().seat == dial && !CONTROL::same(::begun().whose, row))
    return false;
  if (::untouched(page, cell, run, standing)) return false;
  const RIG::Reading reading = RIG::reading(standing.published, run);
  const String said = RIG::refused(standing.published, run, reading);
  if (!said.empty()) note(titled(row) + ": " + said);
  if (reading.read) moved(row, reading.value);
  return reading.read;
}

void SOUND::VIEWS::RACK::escape() {
  if (choosing() || !VIEWS::escaped()) return;
  if (::begun().seat.empty()) return ATTENTION::aim({});
  ::begun().seat.clear();
}
