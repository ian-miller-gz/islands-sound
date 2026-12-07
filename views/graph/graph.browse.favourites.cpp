// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../views.menu.acts.hpp"
#include "graph.browse.favourites.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;

constexpr STRING::Hot FAVOURS = "menu.browse.favourite";
constexpr STRING::Hot UNFAVOURS = "menu.browse.unfavourite";
constexpr STRING::Hot PLUGGED[] = {PLUGIN::NATIVE, PLUGIN::VST3, FAVOURITES};

Vector<Offer> held;

auto standing() -> Vector<Offer> {
  Vector<Offer> rows;
  if (SESSION::favourites().empty()) return rows;
  const Vector<Offer> plugins = catalogued();
  for (const String &name : SESSION::favourites()) {
    const auto at = std::ranges::find(plugins, name, &Offer::name);
    if (at == plugins.end()) continue;
    rows.push_back(*at);
    rows.back().from = rows.back().among = FAVOURITES;
  }
  return rows;
}

auto plug(Whole n) -> Flag {
  if (n >= ::held.size() || ::held[n].directory) return false;
  return std::ranges::contains(::PLUGGED, ::held[n].from);
}

auto kept(Whole n) -> Flag {
  return ::plug(n) &&
         std::ranges::contains(SESSION::favourites(), ::held[n].name);
}

auto unkept(Whole n) -> Flag { return ::plug(n) && !::kept(n); }

void mark(Whole n, Flag on) {
  if (::plug(n)) SESSION::favour(::held[n].name, on);
}

void favour(Whole n) { ::mark(n, true); }
void unfavour(Whole n) { ::mark(n, false); }

const Vector<VIEWS::MENU::Act> ACTS = {
  {::FAVOURS, ::favour, ::unkept}, {::UNFAVOURS, ::unfavour, ::kept}};

}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::favoured(
  const String &filing, Vector<Offer> rows) -> Vector<Offer> {
  if (filing == FAVOURITES) return ::standing();
  if (!filing.empty()) return rows;
  const Vector<Offer> kept = ::standing();
  if (kept.empty()) return rows;
  rows.insert(
    rows.begin(), {.name = FAVOURITES,
                   .from = FAVOURITES,
                   .among = FAVOURITES,
                   .directory = true,
                   .holds = kept.size()});
  return rows;
}

void SOUND::VIEWS::WIRED::BROWSE::favouring(
  GUI::Handle page, const Vector<Offer> &rows) {
  ::held = rows;
  VIEWS::MENU::offer(page, ROWS, ::ACTS);
}
