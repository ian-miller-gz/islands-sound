// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../kind.hpp"
#include "../../text.hpp"
#include "../views.letters.hpp"
#include "signals.panel.hpp"
#include "signals.runs.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::PAGER::NUMBER;

constexpr STRING::Hot LABELLED = "lane.number.label";
constexpr STRING::Hot MEANT = "lane.number.name";
constexpr STRING::Hot NOTHING = "none";
constexpr STRING::Hot AIMLESS = "lane.number.name.nothing";
constexpr STRING::Hot UNNAMED = "lane.number.name.unnamed";
constexpr STRING::Hot BAND = "signals.tools";
constexpr STRING::Hot BETWEEN = " · ";
constexpr Float HEAD = 62.0f;
constexpr Float ROW = 28.0f;

VIEWS::Sided<Whole> paging = {{KIND::CONTROL, KIND::CONTROL}};

auto named() -> Flag {
  return ::paging() == KIND::CONTROL || ::paging() == KIND::LOGIC;
}

auto deep() -> Float {
  const Whole rows = Whole(VIEWS::SIGNALS::continuous()) + Whole(::named()) +
                     Whole(::paging() == KIND::CONTROL);
  return ::HEAD + ::ROW * Float(rows);
}

void pages(GUI::Handle page) {
  const Flag numbered = ::paging() == KIND::CONTROL;
  GUI::set(page, ::NUMBER, GUI::Visibility{numbered});
  GUI::set(page, ::LABELLED, GUI::Visibility{numbered});
  GUI::set(page, ::MEANT, GUI::Visibility{::named()});
  GUI::set(
    page, ::BAND, GUI::Extent{GUI::GET::extent(page, ::BAND).w, ::deep()});
}

auto labelled() -> String {
  const String word = VIEWS::SIGNALS::named(), suffix = VIEWS::SIGNALS::unit();
  if (word.empty() || suffix.empty() || ::paging() == KIND::LOGIC) return word;
  return word + ::BETWEEN + suffix;
}

auto titled() -> String {
  const String meant = ::labelled();
  const Flag bare = meant.empty() || meant == TEXT::get(::AIMLESS);
  return bare ? TEXT::get(::UNNAMED) : meant;
}

}  // namespace

void SOUND::VIEWS::SIGNALS::pager() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::pages(page);
  PAGER::dial(page);
  VIEWS::LETTERS::fit(page, ::MEANT, ::titled());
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
