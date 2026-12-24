// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../timeline.hpp"
#include "../arranger/arranger.face.hpp"
#include "../views.automate.hpp"
#include "../views.menu.acts.hpp"
#include "../views.why.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;
namespace ARRANGER = SOUND::VIEWS::ARRANGER;

constexpr STRING::Hot EDITS = "menu.trace.edit";
constexpr STRING::Hot PARAMETER = "menu.trace.parameter";
constexpr STRING::Hot VELOCITY = "menu.trace.velocity";

auto shown(Whole row) -> Flag {
  const Whole track = TRACE::attended();
  if (track == NONE) return false;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  return row < lanes.size() && ARRANGER::editable(lanes[row].kind);
}

auto noted(Whole row) -> Flag {
  const Whole track = TRACE::attended();
  if (!::shown(row)) return false;
  return TIMELINE::held().tracks[track].lanes[row].kind == KIND::NOTES;
}

void edit(Whole row) { ARRANGER::edit(TRACE::attended(), row); }

void velocity(Whole row) { ARRANGER::velocity(TRACE::attended(), row); }

auto driving(Whole row) -> Flag {
  const Whole track = TRACE::attended();
  if (!::shown(row)) return false;
  return TIMELINE::held().tracks[track].lanes[row].kind == KIND::CONTROL;
}

void pick(Whole row) { VIEWS::AUTOMATE::pick(TRACE::attended(), row); }

auto played(Whole row) -> Flag {
  return ::shown(row) && VIEWS::WHY::offered(TRACE::attended(), row);
}

void why(Whole row) {
  VIEWS::WHY::raise({.track = TRACE::attended(), .lane = row});
}

const Vector<VIEWS::MENU::Act> ACTS = {
  {::EDITS, ::edit, ::shown},
  {::PARAMETER, ::pick, ::driving},
  {::VELOCITY, ::velocity, ::noted},
  {VIEWS::WHY::ROW, ::why, ::played}};

}  // namespace

void SOUND::VIEWS::TRACE::asked(GUI::Handle page) {
  VIEWS::MENU::offer(page, LANES, ::ACTS);
}
