// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../control.hpp"
#include "../views.ask.hpp"
#include "../views.refusals.hpp"
#include "graph.browse.internal.hpp"
#include "graph.keys.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;
namespace WIRED = SOUND::VIEWS::WIRED;

void landed(const String &path) {
  const COMMANDS::Answer told = land(path);
  if (told.done) WIRED::raise(false);
  VIEWS::TOLD::say(
    told.done ? told.notice : VIEWS::REFUSALS::said(told.notice));
}

}  // namespace

void SOUND::VIEWS::WIRED::BROWSE::took(
  GUI::Handle page, const Vector<Offer> &rows) {
  const Whole row = GUI::GET::cursor(page, ROWS);
  if (row >= rows.size() || echoed(row)) return;
  const Offer &taken = rows[row];
  if (taken.directory) return entered(row), enter(taken.among);
  if (!taken.script.empty()) return WIRED::start(taken.script);
  if (taken.from == FILES) return ::landed(taken.path);
  const String replaced = WIRED::replacing();
  WIRED::raise(false);
  if (devised(taken.from))
    return WIRED::surface(
      surfacing(taken.from), taken.device, taken.lane == NONE ? 0 : taken.lane);
  if (!taken.target.empty()) return WIRED::send(taken.target);
  if (taken.from == WIRED::INPUTS)
    return taken.lane == NONE ? CONTROL::choose(taken.name)
                              : CONTROL::choose(taken.lane);
  if (!replaced.empty()) return void(WIRED::replace(replaced, taken.name));
  WIRED::take(taken.name, ROWS, row);
}
