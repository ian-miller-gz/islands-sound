// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "views.internal.hpp"
#include "views.split.internal.hpp"

namespace {

constexpr STRING::Hot FOCUS = "focus";
constexpr STRING::Hot HELD = "bar held";
constexpr STRING::Hot CLAIM = "keyboard {}";
constexpr STRING::Hot HANDLE = "handle {}";

}  // namespace

void SOUND::VIEWS::SPLIT::state(SHELL::Session &session) {
  const Whole at = lower();
  if (at == NONE) return;
  session.print(
    std::format("split {} {} {}", height(), LOWER, roster()[at].name));
  session.print(
    std::format("{} {} {}", ::FOCUS, REGIONS[focused()], aimed()->name));
  session.print(std::format(
    ::CLAIM, REGIONS[WINDOWS::claimant() == second() ? BELOW : UPPER]));
  if (held()) session.print(::HELD);
  if (GUI::GET::visibility(sheet(), OUTLINE))
    session.print(std::format(
      "outline {} {}", GUI::GET::position(sheet(), OUTLINE).y,
      GUI::GET::extent(sheet(), OUTLINE).h));
  session.print(std::format(::HANDLE, GET::handle()));
  if (roster()[at].state == nullptr) return;
  const Turn turn(true);
  roster()[at].state(session);
}
