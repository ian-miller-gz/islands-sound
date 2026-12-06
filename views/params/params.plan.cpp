// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <format>

#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot ROWS = "params.rows";
constexpr STRING::Hot TITLE = "rig.title";
constexpr STRING::Hot CELL = "c";
constexpr Float LEAST = 300.0f;

Whole pinned = 0;

auto abreast(Float room) -> Whole {
  const Whole fits = std::max(Whole(room / ::LEAST), Whole(1));
  return std::min(::pinned == 0 ? fits : ::pinned, RACK::ABREAST);
}

auto gutter(GUI::Handle page, Float room) -> Float {
  const Float inset = GUI::GET::position(page, ::TITLE).x;
  const Float wide = inset + GUI::GET::extent(page, ::TITLE).w + inset;
  return room - wide < ::LEAST ? 0.0f : wide;
}

auto place(const String &target, Whole &band) -> Whole {
  const String head = String(::ROWS) + ".";
  if (!target.starts_with(head)) return NONE;
  const char *end = target.data() + target.size();
  const auto read = std::from_chars(target.data() + head.size(), end, band);
  if (read.ec != std::errc{}) return NONE;
  const String rest(read.ptr, end);
  Whole cell = 0;
  if (rest.starts_with(String(".") + ::CELL))
    std::from_chars(rest.data() + 2, rest.data() + rest.size(), cell);
  return cell;
}

}  // namespace

auto SOUND::VIEWS::RACK::planned(GUI::Handle page) -> Plan {
  Plan plan = {.rows = rows()};
  const Float room = GUI::GET::measured(page, ::ROWS).w;
  plan.gutter = ::gutter(page, room);
  plan.abreast = ::abreast(room - plan.gutter);
  plan.wide = (room - plan.gutter) / Float(plan.abreast);
  plan.bands = bands(plan.rows, plan.abreast);
  plan.column = column(page, plan.rows, plan.wide);
  return plan;
}

void SOUND::VIEWS::RACK::pin(Whole abreast) { ::pinned = abreast; }

auto SOUND::VIEWS::RACK::celled(const String &band, Whole place) -> String {
  return place == 0 ? band : std::format("{}.{}{}", band, ::CELL, place);
}

auto SOUND::VIEWS::RACK::banded(const Plan &plan, Whole row) -> Whole {
  for (Whole band = 0; band < plan.bands.size(); ++band)
    if (std::ranges::contains(plan.bands[band].cells, row)) return band;
  return NONE;
}

auto SOUND::VIEWS::RACK::celled(GUI::Handle page, const Plan &plan, Whole row)
  -> String {
  const Whole band = banded(plan, row);
  const Whole first = GUI::GET::first(page, ::ROWS);
  if (band == NONE || band < first) return {};
  const String seat = std::format("{}.{}", ::ROWS, band - first);
  if (!GUI::GET::visibility(page, seat.c_str())) return {};
  const Vector<Whole> &cells = plan.bands[band].cells;
  return celled(seat, Whole(std::ranges::find(cells, row) - cells.begin()));
}

auto SOUND::VIEWS::RACK::pointed(const Plan &plan, const String &target)
  -> Whole {
  Whole seat = 0;
  const Whole cell = ::place(target, seat);
  const Whole band = GUI::GET::first(VIEWS::document(), ::ROWS) + seat;
  if (cell == NONE || band >= plan.bands.size()) return NONE;
  const Vector<Whole> &cells = plan.bands[band].cells;
  return cells[std::min(cell, Whole(cells.size() - 1))];
}
