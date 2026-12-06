// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../graph.hpp"
#include "../render.hpp"
#include "commands.delivered.hpp"

namespace {
using namespace SOUND;

constexpr Whole NAMED = 1, CHANNEL = 1, LANE = 0;
constexpr STRING::Hot ABSENT = "none";
constexpr STRING::Hot EMPTY = "{} {} 0";

auto spoken(Whole at, Whole stated, Whole from) -> String {
  return at < stated ? std::format("{}", at + from) : String(::ABSENT);
}

}  // namespace

void SOUND::COMMANDS::delivered(SHELL::Session &session) {
  constexpr STRING::Hot WORD = "delivered";
  if (session.arguments.size() <= ::NAMED)
    return session.print("delivered <node>");
  const String &node = session.arguments[::NAMED];
  if (GRAPH::at(node) == NONE)
    return session.print(std::format("delivered refused: no node {}", node));
  const RENDER::Tally tally = RENDER::GET::tally(node);
  Flag any = false;
  for (Whole row = 0; row < RENDER::Tally::ROWS; ++row) {
    if (tally.counts[row] == 0) continue;
    any = true;
    session.print(std::format(
      "{} {} {} {} {:.2f}", WORD, node,
      ::spoken(row, AUDIO::PLUGIN::Event::CHANNELS, ::CHANNEL),
      tally.counts[row], tally.loudest[row]));
  }
  if (!any) session.print(std::format(::EMPTY, WORD, node));
}

void SOUND::COMMANDS::intake(SHELL::Session &session) {
  constexpr STRING::Hot WORD = "intake";
  if (session.arguments.size() <= ::NAMED)
    return session.print("intake <root>");
  const String &root = session.arguments[::NAMED];
  if (!GRAPH::rooted(root))
    return session.print(std::format("intake refused: no root {}", root));
  const Whole lanes = GRAPH::held().nodes[GRAPH::at(root)].outs.size();
  Vector<Whole> counts(lanes + 1, 0);
  const GRAPH::Intake &held = GRAPH::handed(root);
  for (Whole slot = 0; slot < held.size; ++slot)
    ++counts[std::min(held.handed[slot].out, lanes)];
  Flag any = false;
  for (Whole lane = 0; lane < counts.size(); ++lane) {
    if (counts[lane] == 0) continue;
    any = true;
    session.print(std::format(
      "{} {} {} {}", WORD, root, ::spoken(lane, lanes, ::LANE), counts[lane]));
  }
  if (!any) session.print(std::format(::EMPTY, WORD, root));
}
