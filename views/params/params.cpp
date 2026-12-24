// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "params.bypass.hpp"
#include "params.group.hpp"
#include "params.internal.hpp"
#include "params.kept.hpp"
#include "params.map.hpp"
#include "params.overruled.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
using VIEWS::RACK::Row;

constexpr STRING::Hot NAME = "params";
constexpr STRING::Hot ROWS = "params.rows";
constexpr STRING::Hot AIMED = "params.aimed";

void run() {
  const GUI::Handle page = VIEWS::document();
  const Flag spent = VIEWS::RACK::listen(page);
  if (!spent) VIEWS::RACK::escape();
  VIEWS::RACK::title(page);
  VIEWS::RACK::group(page);
  const VIEWS::RACK::Plan plan = VIEWS::RACK::planned(page);
  GUI::set(page, ::ROWS, GUI::Rows{plan.bands.size()});
  VIEWS::RACK::follow(page, plan);
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole band = 0; first + band < plan.bands.size(); ++band) {
    const String cell = std::format("{}.{}", ::ROWS, band);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    VIEWS::RACK::lay(page, cell, plan, plan.bands[first + band]);
  }
  VIEWS::RACK::closed(page);
  VIEWS::RACK::chooser();
  VIEWS::RACK::menu(page);
  VIEWS::RACK::mapped(page);
  VIEWS::journaled(VIEWS::struck());
  VIEWS::RACK::settle();
}

void crop(
  SHELL::Session &session, const VIEWS::RACK::Plan &plan, Whole row,
  const Row &held) {
  const GUI::Handle page = VIEWS::document();
  const String cell = VIEWS::RACK::celled(page, plan, row);
  if (cell.empty()) return;
  const VIEWS::RACK::Standing standing = VIEWS::RACK::read(held);
  if (VIEWS::RACK::fitted(page, cell, standing) != standing.said)
    session.print(std::format("cropped {} {}", row, standing.said));
}

void print(SHELL::Session &session, const Vector<Row> &wanted) {
  const GUI::Handle page = VIEWS::document();
  const VIEWS::RACK::Plan plan = VIEWS::RACK::planned(page);
  const Float column = plan.column;
  for (Whole row = 0; row < wanted.size(); ++row) {
    const Row &held = wanted[row];
    session.print(std::format("row {} {}", row, VIEWS::RACK::stated(held)));
    if (VIEWS::RACK::head(held)) continue;
    const String whole = VIEWS::RACK::titled(held);
    if (VIEWS::RACK::cut(page, held, column) != whole)
      session.print(std::format("cut {} {}", row, whole));
    ::crop(session, plan, row, held);
  }
}

void state(SHELL::Session &session) {
  const Vector<Row> wanted = VIEWS::RACK::rows();
  const CONTROL::Reel reel = CONTROL::reel();
  session.print(std::format(
    "params rows {} record {} take {} turned {}", wanted.size(),
    reel.armed ? "armed" : "off", reel.taking ? "running" : "idle",
    reel.turned));
  const String node = VIEWS::RACK::aimed();
  session.print(
    node.empty()
      ? String("aimed none")
      : std::format(
          "aimed {} {}", node, GUI::GET::text(VIEWS::document(), ::AIMED)));
  ::print(session, wanted);
  VIEWS::RACK::bound(session);
  VIEWS::RACK::overruled(session);
  VIEWS::RACK::scripted(session);
  VIEWS::RACK::chooser(session);
}

[[maybe_unused]] const Flag offered = VIEWS::offer(
  {.name = ::NAME,
   .run = ::run,
   .state = ::state,
   .words = VIEWS::RACK::words(),
   .keep = VIEWS::RACK::keep,
   .restore = VIEWS::RACK::restore,
   .shed = VIEWS::RACK::shed});

}  // namespace
