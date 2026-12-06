// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../views.letters.hpp"
#include "params.bypass.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

struct Look {
  STRING::Hot mark, ink, title;
};

constexpr Look LOOKS[] = {{"●", "muted", "ink"}, {"○", "waiting", "waiting"}};

constexpr STRING::Hot AIMED = "params.aimed";
constexpr STRING::Hot SWITCH = "params.bypass";
constexpr Float WEST = 176.0f;
constexpr Float NAMED = 200.0f;
constexpr Float NORTH = 8.0f;

auto switched(const RACK::Row &row) -> Flag {
  const Whole stood = GRAPH::at(row.node);
  return RACK::head(row) && stood != NONE &&
         GRAPH::held().nodes[stood].seat == Node::PLUGIN;
}

auto at(Whole n) -> RACK::Row {
  const Vector<RACK::Row> rows = RACK::rows();
  return n < rows.size() ? rows[n] : RACK::Row{};
}

void flip(const RACK::Row &row) {
  if (::switched(row)) COMMANDS::quieted(row.node, !GRAPH::quieted(row.node));
}

}  // namespace

void SOUND::VIEWS::RACK::bypass(
  GUI::Handle page, const String &cell, const Row &row) {
  const String id = cell + "." + RIG::BYPASSED, head = cell + "." + HEADED;
  const String part = String(RIG::PATTERN) + "." + RIG::BYPASSED;
  const String name = String(RIG::PATTERN) + "." + HEADED;
  const Look &look = ::LOOKS[bypassed(row)];
  GUI::set(page, head.c_str(), GUI::Style{look.ink});
  GUI::set(page, id.c_str(), GUI::Visibility{::switched(row)});
  if (!::switched(row)) return;
  if (GUI::GET::clicked(page, id.c_str())) ::flip(row);
  const Float east = GUI::GET::measured(page, cell.c_str()).w -
                     GUI::GET::extent(page, part.c_str()).w - RIG::AIR;
  const Float y = GUI::GET::position(page, part.c_str()).y;
  GUI::set(page, id.c_str(), GUI::Position{east, y});
  GUI::set(page, id.c_str(), GUI::Text{look.mark});
  const Float room = east - GUI::GET::position(page, name.c_str()).x - RIG::AIR;
  const Float letter = GUI::GET::size(page, name.c_str());
  const String text = LETTERS::cropped(headed(row), room, letter);
  GUI::set(page, head.c_str(), GUI::Text{text});
}

void SOUND::VIEWS::RACK::toggle(Whole n) { ::flip(::at(n)); }

void SOUND::VIEWS::RACK::title(GUI::Handle page) {
  const String node = aimed();
  const Row head{node, NONE};
  const Flag shown = ::switched(head);
  GUI::set(page, ::AIMED, GUI::Text{node.empty() ? node : VIEWS::named(node)});
  GUI::set(page, ::AIMED, GUI::Position{shown ? ::NAMED : ::WEST, ::NORTH});
  GUI::set(page, ::SWITCH, GUI::Visibility{shown});
  if (shown && GUI::GET::clicked(page, ::SWITCH)) ::flip(head);
  const ::Look &worn = ::LOOKS[bypassed(head)];
  GUI::set(page, ::SWITCH, GUI::Text{worn.mark});
  GUI::set(page, ::AIMED, GUI::Style{worn.title});
}

auto SOUND::VIEWS::RACK::bypassed(const Row &row) -> Flag {
  return ::switched(row) && GRAPH::quieted(row.node);
}

auto SOUND::VIEWS::RACK::bypassed(Whole n) -> Flag { return bypassed(::at(n)); }

auto SOUND::VIEWS::RACK::running(Whole n) -> Flag {
  return ::switched(::at(n)) && !bypassed(n);
}
