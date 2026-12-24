// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/playhead.hpp>

#include "../../boards.hpp"
#include "../../score.hpp"
#include "../../transport.hpp"
#include "piano.playhead.hpp"
#include "piano.weights.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "head";
constexpr STRING::Hot MARKED[] = {"playhead", "pagehead"};
constexpr Float HAIR = 2.0f, PAGED = 3.0f;
constexpr Float NORTH = 0.0f;
constexpr Float RAISED = 1.0f;

VIEWS::Sided<Flag> stood, paged;
VIEWS::Sided<Whole> born;

auto pulse() -> Whole {
  return SCORE::pulsed(VIEWS::clock(), TRANSPORT::held().tempos);
}

auto broad() -> Float {
  namespace WEIGHTS = VIEWS::ROLL::WEIGHTS;
  return WEIGHTS::drawn(WEIGHTS::Face{::PAGED});
}

void seat(GUI::Handle page, const String &id) {
  BOARDS::place(
    page, VIEWS::ROLL::board().c_str(), "panel", id, {},
    {::HAIR, VIEWS::ROLL::ROWS::deep()});
  GUI::set(page, id.c_str(), GUI::Style{::MARKED[VIEWS::ROLL::papered()]});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  ::stood() = true;
  ::paged() = VIEWS::ROLL::papered();
}

}  // namespace

void SOUND::VIEWS::ROLL::SHED::head() {
  if (VIEWS::reborn(::born())) ::stood() = false;
  if (!::stood()) return;
  BOARDS::drop(document(), board() + "." + ::STEM);
  ::stood() = false;
}

void SOUND::VIEWS::ROLL::head() {
  const GUI::Handle page = document();
  const String id = board() + "." + ::STEM;
  if (VIEWS::reborn(::born())) ::stood() = false;
  if (::paged() != papered()) SHED::head();
  if (!::stood()) ::seat(page, id);
  const Float scale = GUI::NGA::GET::zoom(page, board().c_str()).value;
  const SYSTEMS::Place at = SYSTEMS::placed(::pulse());
  const GUI::SAC::PLAYHEAD::Mark mark =
    GUI::SAC::PLAYHEAD::blade(at.x, scale, ::HAIR);
  const SYSTEMS::System &row = SYSTEMS::GET::systems()[at.system];
  const Float zone = papered() ? SHEET::GET::sheet().source.zone : ::NORTH;
  GUI::set(page, id.c_str(), GUI::Position{mark.at, row.north + zone});
  GUI::set(
    page, id.c_str(),
    GUI::Extent{papered() ? ::broad() : mark.wide, row.deep - zone});
}

void SOUND::VIEWS::ROLL::head(SHELL::Session &session) {
  session.print(
    std::format(
      "head pulse {} frame {}", ::pulse(), TRANSPORT::marker().position));
}
