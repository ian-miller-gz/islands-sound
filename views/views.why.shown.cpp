// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.why.shown.hpp"

#include <iterator>

#include "../stage.hpp"
#include "arranger/arranger.face.hpp"
#include "lane/lane.scope.hpp"
#include "views.attention.hpp"
#include "views.automate.hpp"
#include "views.settings.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;

constexpr STRING::Hot TRACKS = "tracks.rows";
constexpr STRING::Hot GRAPHED = "graph";

void selected(const Cause &cause) {
  if (cause.at.track == NONE) return;
  GUI::set(VIEWS::WINDOWS::face(), ::TRACKS, GUI::Cursor{cause.at.track});
}

void nowhere(const Cause &) {}

void clip(const Cause &cause) {
  using namespace VIEWS;
  ::selected(cause);
  if (!ARRANGER::edit(cause.at.track, cause.at.lane)) return;
  LANE::scope(LANE::faced(LANE::marked()), cause.at.placement);
}

void track(const Cause &cause) {
  ::selected(cause);
  VIEWS::ARRANGER::session(VIEWS::SPLIT::focused());
}

void device(const Cause &cause) {
  ::selected(cause);
  VIEWS::choose(::GRAPHED);
  VIEWS::ATTENTION::aim(VIEWS::ATTENTION::current(), cause.at.node);
}

void automation(const Cause &cause) {
  VIEWS::AUTOMATE::open({.node = cause.at.node, .parameter = STAGE::VOLUME});
}

void settings(const Cause &) { VIEWS::SETTINGS::raise(); }

using Showing = void (*)(const Cause &cause);

constexpr Showing SHOWINGS[] = {::nowhere, ::clip,       ::track,
                                ::device,  ::automation, ::settings};
static_assert(std::size(SHOWINGS) == DIAGNOSIS::PLACES);

}  // namespace

void SOUND::VIEWS::WHY::show(const DIAGNOSIS::Cause &cause) {
  ::SHOWINGS[cause.place](cause);
}
