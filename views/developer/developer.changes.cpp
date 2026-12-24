// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
using PROPOSALS::Change;

constexpr STRING::Hot LIST = "developer.changes";
constexpr STRING::Hot REVERT = "developer.revert";
constexpr STRING::Hot CHANGED = "developer.changed";
constexpr STRING::Hot DETAIL = "developer.detail";
constexpr STRING::Hot ROW = "{}.{}.{}", NAMED = "{} {} {}";

auto named(const Change &change) -> String {
  const CONSTANTS::Constant *constant = CONSTANTS::found(change.id);
  if (change.what == PROPOSALS::CONSTANT && constant != nullptr)
    return constant->name;
  const String kind = change.dress.empty() ? change.what : change.dress;
  if (change.what == PROPOSALS::NODE)
    return std::format("{} {}", change.id, change.key);
  if (change.key.empty()) return std::format("{} {}", change.what, change.id);
  return std::format(::NAMED, kind, change.id, change.key);
}

void laid(Whole seat, Whole row) {
  const GUI::Handle panel = DEVELOPER::panel();
  const Change change = PROPOSALS::held()[row];
  const auto cell = [seat](STRING::Hot part) {
    return std::format(::ROW, ::LIST, seat, part);
  };
  const String name = cell("name"), restore = cell("restore");
  GUI::set(panel, name.c_str(), GUI::Text{::named(change)});
  VIEWS::LETTERS::fit(
    panel, cell("values").c_str(),
    TEXT::fill(::CHANGED, change.before, change.after));
  GUI::TIP::note(
    panel, name.c_str(),
    TEXT::fill(::DETAIL, change.id, change.where, change.when));
  if (GUI::GET::clicked(panel, restore.c_str())) PROPOSALS::restore(row);
}

}  // namespace

void SOUND::VIEWS::DEVELOPER::PANEL::changes() {
  const GUI::Handle panel = DEVELOPER::panel();
  const Flag here = paged() == PAGE::CHANGE;
  GUI::set(
    panel, ::REVERT, GUI::Visibility{here && !PROPOSALS::held().empty()});
  if (!here) return;
  if (GUI::GET::clicked(panel, ::REVERT)) PROPOSALS::restore();
  GUI::set(panel, ::LIST, GUI::Rows{PROPOSALS::held().size()});
  const Whole first = GUI::GET::first(panel, ::LIST);
  const Whole window = GUI::GET::window(panel, ::LIST);
  for (Whole seat = 0; seat < window; ++seat)
    if (first + seat < PROPOSALS::held().size()) ::laid(seat, first + seat);
}
