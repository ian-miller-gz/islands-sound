// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../graph.hpp"
#include "../../script.hpp"
#include "graph.browse.rested.hpp"
#include "graph.browse.starters.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;

struct Starter {
  STRING::Hot name, lines;
};

constexpr Starter TABLE[] = {
  {"stop", "stop"},
  {"loop", "loop on"},
  {"unloop", "loop off"},
  {"dark", "settings shade dark"},
  {"light", "settings shade light"}};

auto shelf(const String &home) -> String { return home + WITHIN + STARTERS; }

auto directory(const String &home) -> Offer {
  return {
    .name = STARTERS,
    .from = GRAPH::from(SCRIPT::NAME),
    .among = ::shelf(home),
    .directory = true,
    .holds = std::size(TABLE)};
}

auto row(const Starter &one, const String &filing) -> Offer {
  return {
    .name = one.name,
    .from = GRAPH::from(SCRIPT::NAME),
    .among = filing,
    .reading = one.lines,
    .script = one.lines};
}

}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::started(const String &filing)
  -> Vector<Offer> {
  const String home = path(SCRIPT::NAME);
  Vector<Offer> rows;
  if (home.empty() || rested(SCRIPT::NAME)) return rows;
  if (filing == home) rows.push_back(::directory(home));
  if (filing != ::shelf(home)) return rows;
  for (const Starter &one : TABLE) rows.push_back(::row(one, filing));
  return rows;
}
