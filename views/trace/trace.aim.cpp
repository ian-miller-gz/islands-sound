// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../control.hpp"
#include "../views.attention.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;

String mirrored;

auto row(const Vector<GRAPH::TRACE::Step> &steps, const String &node) -> Whole {
  for (Whole at = 0; at < steps.size(); ++at)
    if (steps[at].node == node) return at;
  return NONE;
}

}  // namespace

void SOUND::VIEWS::TRACE::aimed(
  GUI::Handle page, const Vector<GRAPH::TRACE::Step> &steps) {
  const Whole cursor = GUI::GET::cursor(page, ROWS);
  const Flag opened = GUI::GET::activated(page, ROWS);
  const Flag taken = GUI::GET::selected(page, ROWS) || opened;
  if (taken && cursor < steps.size()) {
    ATTENTION::aim(ATTENTION::current(), steps[cursor].node);
    ::mirrored = steps[cursor].node;
    WIRED::pick(page, ::mirrored);
    if (opened) WIRED::open(::mirrored);
  }
  const String aim = ATTENTION::aimed(ATTENTION::current());
  if (aim == ::mirrored) return;
  ::mirrored = aim;
  const Whole at = ::row(steps, aim);
  if (at != NONE) GUI::set(page, ROWS, GUI::Cursor{at});
}

void SOUND::VIEWS::TRACE::aimed(SHELL::Session &session) {
  session.print(std::format("cursor {}", GUI::GET::cursor(document(), ROWS)));
}
