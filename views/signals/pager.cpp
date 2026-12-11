// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../kind.hpp"
#include "../views.letters.hpp"
#include "signals.panel.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::PAGER::NUMBER;

constexpr STRING::Hot LABELLED = "lane.number.label";
constexpr STRING::Hot MEANT = "lane.number.name";
constexpr STRING::Hot NOTHING = "none";
constexpr STRING::Hot BETWEEN = " · ";

VIEWS::Sided<Whole> paging = {{KIND::CONTROL, KIND::CONTROL}};

void pages(GUI::Handle page) {
  const Flag numbered = ::paging() == KIND::CONTROL;
  GUI::set(page, ::NUMBER, GUI::Visibility{numbered});
  GUI::set(page, ::LABELLED, GUI::Visibility{numbered});
  GUI::set(
    page, ::MEANT, GUI::Visibility{numbered || ::paging() == KIND::LOGIC});
}

auto labelled() -> String {
  const String word = VIEWS::SIGNALS::named(), suffix = VIEWS::SIGNALS::unit();
  if (word.empty() || suffix.empty() || ::paging() == KIND::LOGIC) return word;
  return word + ::BETWEEN + suffix;
}

}  // namespace

void SOUND::VIEWS::SIGNALS::pager() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::pages(page);
  PAGER::dial(page);
  VIEWS::LETTERS::fit(page, ::MEANT, ::labelled());
}

auto SOUND::VIEWS::SIGNALS::paged() -> Whole { return ::paging(); }

void SOUND::VIEWS::SIGNALS::paged(Whole kind) { ::paging() = kind; }

void SOUND::VIEWS::SIGNALS::pager(SHELL::Session &session) {
  const String meant = ::labelled(), plugin = mapped();
  const Flag numbered = ::paging() == KIND::CONTROL;
  session.print(
    std::format(
      "pager kind {} number {} cell {} label {} map {}", KIND::spoken(paged()),
      number() == NONE ? String(::NOTHING) : std::to_string(number()),
      numbered ? "shown" : "hidden", meant.empty() ? String(::NOTHING) : meant,
      plugin.empty() ? String(::NOTHING) : plugin));
  const String node = governs();
  session.print(
    std::format("governs {}", node.empty() ? String(::NOTHING) : node));
}
