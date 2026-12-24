// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../arrangement/arrangement.face.hpp"
#include "../lane/lane.face.hpp"
#include "../lane/lane.kept.hpp"
#include "../views.split.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::ARRANGER;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";
constexpr STRING::Hot SESSION = "session";

auto page() -> Whole { return VIEWS::ARRANGER::turned(); }

auto stander() -> const VIEWS::View & { return facing(region()); }

auto lowered() -> Flag { return faced(BELOW) != nullptr; }

void band() {
  if (!VIEWS::TOOLS::serves()) return;
  const GUI::Handle page = VIEWS::TOOLS::page();
  const String id = String(NAME) + "." + ::SESSION;
  if (GUI::GET::clicked(page, id.c_str())) VIEWS::ARRANGER::turned(NONE);
  GUI::set(page, id.c_str(), GUI::Style{::page() == NONE ? ::MARKED : ::PLAIN});
}

void run() {
  const GUI::Handle page = VIEWS::document();
  if (region() == BELOW && !seen(BELOW))
    turned(BELOW, paged(UPPER) == NONE ? offered().kind : NONE);
  VIEWS::ARRANGER::follow();
  ::band();
  VIEWS::ARRANGER::label();
  VIEWS::ARRANGER::stand(page);
}

void state(SHELL::Session &session) {
  const VIEWS::View &stands = ::stander();
  session.print(
    std::format(
      "arranger page {} face {}", VIEWS::ARRANGER::spoken(), stands.name));
  if (::lowered())
    session.print(
      std::format(
        "arranger lower {} focus {}", spoken(BELOW),
        facing(VIEWS::SPLIT::focused()).name));
  VIEWS::LANE::marked(session);
  VIEWS::LANE::faces(session);
  if (stands.state != nullptr) stands.state(session);
}

[[maybe_unused]] const Flag offered = VIEWS::offer(
  {.name = NAME,
   .opening = true,
   .controls = {VIEWS::ZOOM, VIEWS::PAN},
   .run = ::run,
   .door = VIEWS::ARRANGER::door,
   .state = ::state,
   .words = VIEWS::ARRANGER::words(),
   .faced = VIEWS::ARRANGER::faced,
   .keep = VIEWS::ARRANGER::keep,
   .restore = VIEWS::ARRANGER::restore,
   .shed = VIEWS::ARRANGER::shed,
   .carry = VIEWS::ARRANGER::carry,
   .carried = VIEWS::ARRANGER::carried});
[[maybe_unused]] const Flag owned = VIEWS::ARRANGER::own();

}  // namespace

auto SOUND::VIEWS::ARRANGER::faced() -> const View * { return &::stander(); }
