// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "developer.panel.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace PICK = DEVELOPER::PICK;

constexpr STRING::Hot PICKER = "developer.pick", PLATE = "developer.plate";
constexpr STRING::Hot FOLD = "developer.fold", OFF = "developer.off";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";

struct Tab {
  STRING::Hot tab = "", plate = "", page = "";
};

constexpr Tab TABS[] = {
  {"developer.control.tab", "developer.control.tab.plate", "developer.control"},
  {"developer.constants.tab", "developer.constants.tab.plate",
   "developer.constants"},
  {"developer.changes.tab", "developer.changes.tab.plate",
   "developer.changes"}};

struct Dress {
  STRING::Hot plate = "", label = "";
};

constexpr Dress RESTING = {"tab", "tabword"};
constexpr Dress STANDING = {"standing", "standingword"};

struct Act {
  STRING::Hot button = "";
  void (*act)() = nullptr;
};

constexpr Act ACTS[] = {
  {"developer.undo", [] { PROPOSALS::undo(); }},
  {"developer.redo", [] { PROPOSALS::redo(); }},
  {"developer.export", DEVELOPER::PANEL::exported}};

Whole standing = DEVELOPER::PAGE::CONTROL;

}  // namespace

auto SOUND::VIEWS::DEVELOPER::paged() -> Whole { return ::standing; }

void SOUND::VIEWS::DEVELOPER::paged(Whole page) {
  const GUI::Handle panel = DEVELOPER::panel();
  ::standing = page;
  for (Whole at = 0; at < std::size(::TABS); ++at) {
    const Dress &dress = at == page ? ::STANDING : ::RESTING;
    GUI::set(panel, ::TABS[at].plate, GUI::Style{dress.plate});
    GUI::set(panel, ::TABS[at].tab, GUI::Style{dress.label});
    GUI::set(panel, ::TABS[at].page, GUI::Visibility{at == page});
  }
}

void SOUND::VIEWS::DEVELOPER::PANEL::head() {
  const GUI::Handle panel = DEVELOPER::panel();
  for (Whole at = 0; at < std::size(::TABS); ++at)
    if (GUI::GET::clicked(panel, ::TABS[at].tab)) paged(at);
  for (const Act &act : ::ACTS)
    if (GUI::GET::clicked(panel, act.button)) act.act();
  if (GUI::GET::clicked(panel, ::PICKER)) PICK::latch(!PICK::latched());
  GUI::set(panel, ::PICKER, GUI::Style{PICK::standing() ? ::LIT : ::PLAIN});
  if (GUI::GET::clicked(panel, ::FOLD))
    GUI::set(
      panel, ::PLATE, GUI::Visibility{!GUI::GET::visibility(panel, ::PLATE)});
  foot();
  if (GUI::GET::clicked(panel, ::OFF)) stand(false);
}
