// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/playhead.hpp>
#include <island/gui/window.hpp>

#include "../../boards.hpp"
#include "../../score.hpp"
#include "../../transport.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "head";
constexpr STRING::Hot MARKED = "playhead";
constexpr Float HAIR = 2.0f;
constexpr Float NORTH = 0.0f;
constexpr Float RAISED = 1.0f;

VIEWS::Sided<Flag> stood;
VIEWS::Sided<Whole> born;

auto pulse() -> Whole {
  return SCORE::pulsed(VIEWS::clock(), TRANSPORT::held().tempos);
}

void seat(GUI::Handle page, const String &id) {
  BOARDS::place(
    page, VIEWS::ROLL::board().c_str(), "panel", id, {},
    {::HAIR, VIEWS::ROLL::ROWS::deep()});
  GUI::set(page, id.c_str(), GUI::Style{::MARKED});
  GUI::set(page, id.c_str(), GUI::Depth{::RAISED});
  ::stood() = true;
}

auto turned(const VIEWS::ROLL::SYSTEMS::Place &at, Float down) -> Float {
  namespace SYSTEMS = VIEWS::ROLL::SYSTEMS;
  if (!SYSTEMS::GET::wrapped() || !VIEWS::chasing()) return down;
  if (!TRANSPORT::marker().playing) return down;
  const Vector<SYSTEMS::System> &table = SYSTEMS::GET::systems();
  const SYSTEMS::System &next =
    table[std::min(at.system + 1, table.size() - 1)];
  const Flag below = next.top + next.deep > down + VIEWS::ROLL::window().h;
  return below ? at.y : down;
}

}  // namespace

void SOUND::VIEWS::ROLL::chase() {
  const GUI::Handle page = document();
  const String id = board();
  const GUI::NGA::Pan held = GUI::NGA::GET::pan(page, id.c_str());
  const SYSTEMS::Place at = SYSTEMS::placed(::pulse());
  GUI::NGA::set(
    page, id.c_str(),
    GUI::NGA::Pan{
      VIEWS::chased(held.x, at.x, window().w), ::turned(at, held.y)});
}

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
  if (!::stood()) ::seat(page, id);
  const Float scale = GUI::NGA::GET::zoom(page, board().c_str()).value;
  const SYSTEMS::Place at = SYSTEMS::placed(::pulse());
  const GUI::SAC::PLAYHEAD::Mark mark =
    GUI::SAC::PLAYHEAD::blade(at.x, scale, ::HAIR);
  GUI::set(page, id.c_str(), GUI::Position{mark.at, at.y + ::NORTH});
  const Float deep = SYSTEMS::GET::systems()[at.system].deep;
  GUI::set(page, id.c_str(), GUI::Extent{mark.wide, deep});
}

void SOUND::VIEWS::ROLL::head(SHELL::Session &session) {
  session.print(
    std::format(
      "head pulse {} frame {}", ::pulse(), TRANSPORT::marker().position));
}
