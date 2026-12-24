// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../text.hpp"
#include "../timeline.hpp"
#include "views.automate.hpp"
#include "views.sing.hpp"

namespace {
using namespace SOUND;
using COMMANDS::SING::Target;

constexpr STRING::Hot ROWS = "sing.rows";
constexpr STRING::Hot KEYS[] = {
  "sing.rows.track", "sing.rows.fresh", "sing.rows.lane"};
constexpr STRING::Hot MARK = "✓ ", BARE = "   ";

Target chosen;

auto named(const Target &target) -> String {
  const Whole held = COMMANDS::SING::seat().track;
  const String &track = TIMELINE::held().tracks[held].name;
  const STRING::Hot key = ::KEYS[target.kind];
  if (target.kind == Target::TRACK) return TEXT::get(key);
  if (target.kind == Target::FRESH) return TEXT::fill(key, track);
  return TEXT::fill(key, VIEWS::AUTOMATE::titled(held, target.lane), track);
}

}  // namespace

void SOUND::VIEWS::SING::listed(GUI::Handle page, Flag fresh) {
  const Vector<Target> targets = COMMANDS::SING::targets();
  if (fresh || !std::ranges::contains(targets, ::chosen))
    ::chosen = COMMANDS::SING::offered();
  const Whole on = std::ranges::find(targets, ::chosen) - targets.begin();
  GUI::set(page, ::ROWS, GUI::Rows{targets.size()});
  if (fresh) GUI::set(page, ::ROWS, GUI::Cursor{on});
  if (GUI::GET::activated(page, ::ROWS))
    if (const Whole row = GUI::GET::cursor(page, ::ROWS); row < targets.size())
      ::chosen = targets[row];
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole at = 0; first + at < targets.size(); ++at) {
    const String cell = std::format("{}.{}", ::ROWS, at);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    const Target &row = targets[first + at];
    GUI::set(
      page, cell.c_str(),
      GUI::Text{(row == ::chosen ? ::MARK : ::BARE) + ::named(row)});
  }
}

auto SOUND::VIEWS::SING::target() -> Target { return ::chosen; }
