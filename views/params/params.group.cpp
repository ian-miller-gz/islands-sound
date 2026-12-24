// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../text.hpp"
#include "../views.letters.hpp"
#include "params.group.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;
namespace RIG = SOUND::VIEWS::RIG;

constexpr STRING::Hot LEAD = "params.rows.group.lead";
constexpr STRING::Hot TITLED = "params.group";
constexpr STRING::Hot AIMED = "params.aimed";
constexpr STRING::Hot ABSENT = "menu.group.none";
constexpr Whole FIRST = 1;

auto answering(const RACK::Row &row) -> Flag {
  const Whole stood = GRAPH::at(row.node);
  return RACK::head(row) && stood != NONE &&
         GRAPH::answers(GRAPH::held().nodes[stood]);
}

auto spoken(Whole channel) -> String {
  return channel == NONE ? TEXT::get(::ABSENT)
                         : std::format("{}", channel + ::FIRST);
}

auto choices() -> Vector<String> {
  Vector<String> run = {TEXT::get(::ABSENT)};
  for (Whole channel = 0; channel < KIND::CHANNELS; ++channel)
    run.push_back(::spoken(channel));
  return run;
}

auto door(GUI::Handle page, const String &id, const RACK::Row &row) -> Flag {
  const Flag shown = ::answering(row);
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (!shown) return false;
  const Whole channel = GRAPH::GET::group(row.node);
  const Whole marked = channel == NONE ? 0 : channel + ::FIRST;
  if (GUI::GET::clicked(page, id.c_str()))
    RACK::offer(page, id, row, ::choices(), marked);
  else
    RACK::seated(page, id, row);
  GUI::set(
    page, id.c_str(),
    GUI::Text{std::format("{} {}", TEXT::get(::LEAD), ::spoken(channel))});
  return true;
}

}  // namespace

void SOUND::VIEWS::RACK::group(GUI::Handle page) {
  const Row row{aimed(), NONE};
  if (!::door(page, ::TITLED, row)) return;
  const Float letter = GUI::GET::size(page, ::AIMED) * VIEWS::LETTERS::ADVANCE;
  const Float run = letter * Float(VIEWS::named(row.node).size());
  const Float west = GUI::GET::position(page, ::AIMED).x + run + RIG::AIR;
  const Float north = GUI::GET::position(page, ::TITLED).y;
  GUI::set(page, ::TITLED, GUI::Position{west, north});
}

auto SOUND::VIEWS::RACK::group(
  GUI::Handle page, const String &cell, const Row &row) -> Float {
  const String id = cell + "." + GROUPED, dot = cell + "." + RIG::BYPASSED;
  const String part = String(RIG::PATTERN) + "." + GROUPED;
  if (!::door(page, id, row)) return 0.0f;
  const GUI::Position east = GUI::GET::position(page, dot.c_str());
  const Float west = east.x - GUI::GET::extent(page, part.c_str()).w - RIG::AIR;
  GUI::set(page, id.c_str(), GUI::Position{west, east.y});
  return west;
}

void SOUND::VIEWS::RACK::grouped(const Row &row, Whole pick) {
  COMMANDS::grouped(row.node, pick == 0 ? NONE : pick - ::FIRST);
}
