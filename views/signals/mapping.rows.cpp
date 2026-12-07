// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../control.hpp"
#include "../../graph.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.attention.hpp"
#include "signals.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NONESUCH = "lane.mapping.rows.nonesuch";
constexpr STRING::Hot FURTHER = "...";
constexpr STRING::Hot NAME = "name", WORDS = "words";
constexpr STRING::Hot PLAIN = "ink", GREY = "muted";
constexpr STRING::Hot BARE = "lane.mapping.rows.bare",
                      COUNTED = "lane.mapping.rows.counted";

auto publishing(const String &name) -> VIEWS::SIGNALS::Offer {
  return {.name = name, .words = GRAPH::parameters(name)};
}

auto targeting(const String &node) -> VIEWS::SIGNALS::Offer {
  return {.name = node, .words = VIEWS::parameters(node)};
}

auto landing(const String &root, Whole lane) -> Vector<String> {
  Vector<String> nodes;
  if (root.empty()) return nodes;
  for (const Wire &wire : GRAPH::held().wires) {
    if (wire.from != root || wire.out != lane) continue;
    const Whole stood = GRAPH::at(wire.to);
    if (stood == NONE || GRAPH::held().nodes[stood].plugin.empty()) continue;
    if (std::find(nodes.begin(), nodes.end(), wire.to) == nodes.end())
      nodes.push_back(wire.to);
  }
  std::sort(nodes.begin(), nodes.end());
  const String aim = VIEWS::ATTENTION::aimed();
  const auto found = std::find(nodes.begin(), nodes.end(), aim);
  if (found != nodes.end()) std::rotate(nodes.begin(), found, found + 1);
  return nodes;
}

auto spoken(const VIEWS::SIGNALS::Offer &offer) -> String {
  if (offer.words == NONE) return {};
  if (offer.words == 0) return TEXT::get(::BARE);
  return TEXT::fill(::COUNTED, offer.words);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::reached() -> Vector<Offer> {
  Vector<Offer> rows = {{.name = TEXT::get(::NONESUCH)}};
  const Whole track = attended();
  const Whole lane = laned();
  if (track != NONE && lane != NONE)
    for (const String &node :
         ::landing(TIMELINE::held().tracks[track].root, lane))
      rows.push_back(::targeting(node));
  rows.push_back({.name = String(::FURTHER)});
  return rows;
}

auto SOUND::VIEWS::SIGNALS::offered() -> Vector<Offer> {
  Vector<Offer> rows;
  for (const String &plugin : GRAPH::offers())
    rows.push_back(::publishing(plugin));
  std::sort(rows.begin(), rows.end(), [](const Offer &one, const Offer &two) {
    return one.name < two.name;
  });
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    if (GRAPH::rooted(track.root)) rows.push_back(::publishing(track.name));
  return rows;
}

auto SOUND::VIEWS::SIGNALS::seats(STRING::Hot id, Whole rows) -> Vector<Whole> {
  const GUI::Handle page = document();
  GUI::set(page, id, GUI::Rows{rows});
  const Whole first = GUI::GET::first(page, id);
  Vector<Whole> shown;
  for (Whole seat = 0; first + seat < rows; ++seat) {
    const String cell = std::format("{}.{}", id, seat);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    shown.push_back(first + seat);
  }
  return shown;
}

void SOUND::VIEWS::SIGNALS::listing(STRING::Hot id, const Vector<Offer> &rows) {
  const GUI::Handle page = document();
  const Vector<Whole> shown = seats(id, rows.size());
  for (Whole seat = 0; seat < shown.size(); ++seat) {
    const String cell = std::format("{}.{}", id, seat);
    const Offer &offer = rows[shown[seat]];
    const String name = cell + "." + ::NAME;
    GUI::set(page, name.c_str(), GUI::Text{offer.name});
    GUI::set(
      page, name.c_str(), GUI::Style{offer.words == 0 ? ::GREY : ::PLAIN});
    GUI::set(page, (cell + "." + ::WORDS).c_str(), GUI::Text{::spoken(offer)});
  }
}
