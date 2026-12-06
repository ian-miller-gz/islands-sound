// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../rig/rig.typed.hpp"
#include "params.listen.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
using VIEWS::RACK::Row;

struct Open {
  Row whose;
  String seat;
};
VIEWS::Sided<Open> open;

auto typing(GUI::Handle page, const String &dial) -> Flag {
  return String(GUI::GET::editing(page)) == dial && GUI::GET::seated(page);
}

void opened(
  GUI::Handle page, const String &cell, const String &dial, const Row &row) {
  if (!::typing(page, dial)) return;
  if (::open().seat != dial) ::open().whose = row;
  ::open().seat = dial;
  const String whole = VIEWS::RACK::shown(row);
  const String run = GUI::GET::text(page, dial.c_str());
  if (run == whole || run != VIEWS::RACK::fitted(page, cell, row)) return;
  GUI::set(page, dial.c_str(), GUI::Text{whole});
  GUI::set(page, dial.c_str(), GUI::Caret{.at = whole.size(), .from = 0});
}

auto untouched(
  GUI::Handle page, const String &cell, const String &run,
  const Row &row) -> Flag {
  return run == VIEWS::RACK::shown(row) ||
         run == VIEWS::RACK::fitted(page, cell, row);
}

auto seated(GUI::Handle page, const VIEWS::RACK::Plan &plan) -> String {
  const auto found = std::ranges::find(plan.rows, ::open().whose);
  if (found == plan.rows.end()) return {};
  const String cell =
    VIEWS::RACK::celled(page, plan, Whole(found - plan.rows.begin()));
  return cell.empty() ? cell : cell + "." + VIEWS::RACK::DIALLED;
}

}  // namespace

void SOUND::VIEWS::RACK::follow(GUI::Handle page, const Plan &plan) {
  if (::open().seat.empty() || !::typing(page, ::open().seat)) return;
  const String dial = ::seated(page, plan);
  if (dial == ::open().seat) return;
  const String run = GUI::GET::text(page, ::open().seat.c_str());
  const GUI::Caret caret = GUI::GET::caret(page, ::open().seat.c_str());
  GUI::edit(page, dial.c_str());
  ::open().seat = dial;
  if (dial.empty()) return;
  GUI::set(page, dial.c_str(), GUI::Text{run});
  GUI::set(page, dial.c_str(), caret);
}

void SOUND::VIEWS::RACK::closed(GUI::Handle page) {
  if (!::open().seat.empty() && !::typing(page, ::open().seat))
    ::open().seat.clear();
}

void SOUND::VIEWS::RACK::typed(
  GUI::Handle page, const String &cell, const Row &row) {
  const String dial = cell + "." + DIALLED;
  ::opened(page, cell, dial, row);
  if (!GUI::GET::committed(page, dial.c_str())) return;
  const String run = GUI::GET::text(page, dial.c_str());
  if (::open().seat == dial && ::open().whose != row) return;
  if (::untouched(page, cell, run, row)) return;
  const AUDIO::PLUGIN::Control published = described(row);
  const RIG::Reading reading = RIG::reading(published, run);
  const String said = RIG::refused(published, run, reading);
  if (!said.empty()) note(titled(row) + ": " + said);
  if (reading.read) moved(row, reading.value);
}

void SOUND::VIEWS::RACK::escape() {
  if (choosing() || !VIEWS::escaped()) return;
  if (::open().seat.empty()) return ATTENTION::aim({});
  ::open().seat.clear();
}
