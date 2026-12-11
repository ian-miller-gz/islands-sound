// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../kind.hpp"
#include "../views.internal.hpp"
#include "signals.bend.hpp"
#include "signals.events.hpp"
#include "signals.overridden.hpp"
#include "signals.plotted.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "signals";
constexpr STRING::Hot RULER = "ruler";
constexpr STRING::Hot RAIL = "rail";

auto split() -> Flag { return true; }

void run() {
  const Flag written = !VIEWS::SIGNALS::orphaned();
  if (written) VIEWS::SIGNALS::hands();
  VIEWS::SIGNALS::EVENTS::run(VIEWS::document());
  VIEWS::SIGNALS::keyed();
  if (written) VIEWS::SIGNALS::menu();
  VIEWS::SIGNALS::bound();
  VIEWS::SIGNALS::chase();
  VIEWS::SIGNALS::pager();
  VIEWS::SIGNALS::mapping();
  VIEWS::SIGNALS::numbers();
  VIEWS::SIGNALS::bench();
  if (written) VIEWS::SIGNALS::easel();
  VIEWS::SIGNALS::ruler();
  VIEWS::asked(
    VIEWS::SIGNALS::strip(), VIEWS::SIGNALS::marks(), VIEWS::SIGNALS::rung(),
    VIEWS::pulsed, VIEWS::OFFER::SIGNALS);
  VIEWS::SIGNALS::rail();
  VIEWS::SIGNALS::grid();
  VIEWS::SIGNALS::range();
  VIEWS::SIGNALS::ends();
  VIEWS::SIGNALS::head();
  VIEWS::SIGNALS::plates();
  VIEWS::SIGNALS::repeats(VIEWS::document());
  VIEWS::SIGNALS::restore();
}

void state(SHELL::Session &session) {
  session.print(
    std::format(
      "signals plates {} page {} kind {}", VIEWS::SIGNALS::shown().size(),
      VIEWS::SIGNALS::number() == NONE
        ? String("none")
        : std::to_string(VIEWS::SIGNALS::number()),
      KIND::spoken(VIEWS::SIGNALS::paged())));
  session.print(
    std::format(
      "scale across {:g} down {:g}", VIEWS::SIGNALS::scaled(),
      VIEWS::SIGNALS::sunk()));
  VIEWS::SIGNALS::pager(session);
  VIEWS::SIGNALS::mapping(session);
  VIEWS::SIGNALS::numbers(session);
  VIEWS::SIGNALS::bench(session);
  VIEWS::SIGNALS::easel(session);
  VIEWS::SIGNALS::aimed(session);
  VIEWS::SIGNALS::ruler(session);
  VIEWS::SIGNALS::rail(session);
  VIEWS::SIGNALS::grid(session);
  VIEWS::SIGNALS::range(session);
  VIEWS::SIGNALS::head(session);
  VIEWS::SIGNALS::plates(session);
  VIEWS::SIGNALS::repeats(session);
  VIEWS::SIGNALS::plotted(session);
  VIEWS::SIGNALS::restore(session);
  VIEWS::SIGNALS::EVENTS::state(session);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::face() -> const VIEWS::View & {
  static const View unit = {
    .name = ::NAME,
    .split = ::split,
    .least = least,
    .controls = {ZOOM, PAN},
    .run = ::run,
    .state = ::state,
    .overview = overview,
    .shed = shed};
  return unit;
}

auto SOUND::VIEWS::SIGNALS::board() -> String {
  return String(::NAME) + "." + BOARD;
}

auto SOUND::VIEWS::SIGNALS::strip() -> String {
  return String(::NAME) + "." + ::RULER;
}

auto SOUND::VIEWS::SIGNALS::column() -> String {
  return String(::NAME) + "." + ::RAIL;
}
