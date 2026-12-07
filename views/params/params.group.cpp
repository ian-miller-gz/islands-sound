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

void cropped(
  GUI::Handle page, const String &cell, const RACK::Row &row, Float east) {
  const String head = cell + "." + RACK::HEADED;
  const String name = String(RIG::PATTERN) + "." + RACK::HEADED;
  const Float room = east - GUI::GET::position(page, name.c_str()).x - RIG::AIR;
  const Float letter = GUI::GET::size(page, name.c_str());
  GUI::set(
    page, head.c_str(),
    GUI::Text{VIEWS::LETTERS::cropped(RACK::headed(row), room, letter)});
}

}  // namespace

void SOUND::VIEWS::RACK::group(
  GUI::Handle page, const String &cell, const Row &row) {
  const String id = cell + "." + GROUPED, dot = cell + "." + RIG::BYPASSED;
  const String part = String(RIG::PATTERN) + "." + GROUPED;
  const Flag shown = ::answering(row);
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (!shown) return;
  const Whole channel = GRAPH::GET::group(row.node);
  const Whole marked = channel == NONE ? 0 : channel + ::FIRST;
  if (GUI::GET::clicked(page, id.c_str()))
    offer(page, id, row, ::choices(), marked);
  else
    seated(page, id, row);
  const GUI::Position east = GUI::GET::position(page, dot.c_str());
  const Float west = east.x - GUI::GET::extent(page, part.c_str()).w - RIG::AIR;
  GUI::set(page, id.c_str(), GUI::Position{west, east.y});
  GUI::set(
    page, id.c_str(),
    GUI::Text{std::format("{} {}", TEXT::get(::LEAD), ::spoken(channel))});
  ::cropped(page, cell, row, west);
}

void SOUND::VIEWS::RACK::grouped(const Row &row, Whole pick) {
  COMMANDS::grouped(row.node, pick == 0 ? NONE : pick - ::FIRST);
}
