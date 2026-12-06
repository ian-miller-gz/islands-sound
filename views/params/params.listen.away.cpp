// SPDX-License-Identifier: AGPL-3.0-or-later
#include "params.listen.hpp"
#include "params.map.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot ROWS = "params.rows.";
constexpr STRING::Hot ARMS = ".arm";
constexpr STRING::Hot MENU = "menu";
constexpr STRING::Hot NOWHERE = "";

auto armed(GUI::Handle page) -> Flag {
  for (const GUI::Event &event : GUI::GET::events(page)) {
    const String id(event.id);
    if (
      event.kind == GUI::Event::PRESSED && id.starts_with(::ROWS) &&
      id.ends_with(::ARMS))
      return true;
  }
  return false;
}

}  // namespace

auto SOUND::VIEWS::RACK::away(GUI::Handle page) -> Flag {
  return VIEWS::elsewhere(::NOWHERE, ::MENU) &&
         VIEWS::elsewhere(::NOWHERE, MAPPED) &&
         VIEWS::elsewhere(::NOWHERE, LISTENED) && !::armed(page);
}
