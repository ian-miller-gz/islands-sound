// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../history.hpp"
#include "../../text.hpp"
#include "../views.refusals.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ADRIFT = "graph.notice.adrift";
constexpr STRING::Hot MISSING = "graph.notice.missing";
constexpr STRING::Hot CIRCLED = "graph.notice.circled";
constexpr STRING::Hot CHANNELLED = "graph.notice.channelled";

Map<GUI::Handle, Flag> cutting;

struct End {
  String node;
  Whole port = NONE;
};

auto ended(STRING::Cold id, STRING::Hot side) -> End {
  const String worn(id);
  const auto dot = worn.rfind('.');
  if (dot == String::npos) return {};
  const String tail = worn.substr(dot + 1);
  const String faced(side);
  if (!tail.starts_with(faced)) return {};
  const Whole row = GUI::SAC::SEAT::row(worn, VIEWS::WIRED::board().c_str());
  if (row >= GRAPH::held().nodes.size()) return {};
  return {
    GRAPH::held().nodes[row].name,
    Whole(std::strtoul(tail.c_str() + faced.size(), nullptr, 10))};
}

void said(GUI::Handle page, const String &text) {
  GUI::set(page, VIEWS::WIRED::NOTICE, GUI::Text{text});
}

void made(GUI::Handle page, const GUI::NGA::Link &link) {
  const End from = ::ended(link.from, VIEWS::WIRED::OUT);
  const End to = ::ended(link.to, VIEWS::WIRED::IN);
  if (from.node.empty() || to.node.empty())
    return ::said(page, TEXT::get(ADRIFT));
  const STRING::Hot refused =
    GRAPH::refusal(from.node, from.port, to.node, to.port);
  if (refused[0] != '\0') return ::said(page, VIEWS::REFUSALS::said(refused));
  GRAPH::hookup(from.node, from.port, to.node, to.port);
  HISTORY::record(
    {.act = "wire", .graph = {.wires = {GRAPH::held().wires.back()}}});
  const Wire drawn = {from.node, from.port, to.node, to.port};
  ::said(page, GRAPH::dormant(drawn) ? TEXT::get(CIRCLED) : String());
}

void parted(GUI::Handle page, const GUI::NGA::Link &link, Vector<Wire> &gone) {
  const End from = ::ended(link.from, VIEWS::WIRED::OUT);
  const End to = ::ended(link.to, VIEWS::WIRED::IN);
  if (from.node.empty() || to.node.empty())
    return ::said(page, TEXT::get(ADRIFT));
  if (!GRAPH::unwire(from.node, from.port, to.node, to.port))
    return ::said(
      page,
      TEXT::get(
        GRAPH::hears(to.node, from.node, from.port) ? CHANNELLED : MISSING));
  gone.push_back({from.node, from.port, to.node, to.port});
  ::said(page, "");
}

void severed(GUI::Handle page, const Vector<GUI::NGA::Link> &cut) {
  Vector<Wire> gone;
  for (const GUI::NGA::Link &link : cut) ::parted(page, link, gone);
  Flag &open = ::cutting[page];
  if (!gone.empty()) {
    if (!std::exchange(open, true)) HISTORY::begin();
    HISTORY::record(
      {.act = "unwire", .verb = Edit::REMOVED, .graph = {.wires = gone}});
  }
  if (open && !GUI::GET::held(page)) {
    open = false;
    HISTORY::end();
  }
}

}  // namespace

auto SOUND::VIEWS::WIRED::hands() -> Flag {
  const GUI::Handle page = document();
  const Vector<GUI::NGA::Link> drawn = GUI::NGA::GET::joined(page);
  const Vector<GUI::NGA::Link> cut = GUI::NGA::GET::cut(page);
  for (const GUI::NGA::Link &link : drawn) ::made(page, link);
  ::severed(page, cut);
  carried(page);
  const Flag clicked = pinned();
  return !drawn.empty() || !cut.empty() || clicked;
}
