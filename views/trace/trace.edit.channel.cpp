// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string>

#include "../../commands.hpp"
#include "../../kind.hpp"
#include "trace.edit.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;

constexpr STRING::Hot DOOR = "trace.edit.channel";
constexpr STRING::Hot LABEL = "trace.edit.channelled";
constexpr STRING::Hot UNSET = "none";
constexpr Whole BASE = 1;

auto rows() -> const Vector<String>& {
  static const Vector<String> said = [] {
    Vector<String> rows = {String(::UNSET)};
    for (Whole channel = 0; channel < KIND::CHANNELS; ++channel)
      rows.push_back(EDIT::spoken(channel));
    return rows;
  }();
  return said;
}

}  // namespace

auto SOUND::VIEWS::TRACE::EDIT::spoken(Whole channel) -> String {
  return channel == NONE ? String(::UNSET) : std::to_string(channel + ::BASE);
}

auto SOUND::VIEWS::TRACE::EDIT::channelling(GUI::Handle page) -> Flag {
  const Flag shown = KIND::channelled(held()->kind);
  GUI::set(page, ::LABEL, GUI::Visibility{shown});
  GUI::set(page, ::DOOR, GUI::Visibility{shown});
  const Whole row = VIEWS::MENU::taken(::DOOR);
  if (row < ::rows().size())
    COMMANDS::channel(sheet().track, sheet().lane, ::rows()[row]);
  if (shown && GUI::GET::clicked(page, ::DOOR))
    VIEWS::MENU::raise(::rows(), ::DOOR, ::DOOR);
  GUI::set(page, ::DOOR, GUI::Text{shown ? spoken(held()->channel) : String()});
  return row != NONE;
}
