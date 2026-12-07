// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../graph.hpp"
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "graph.browse.called.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;
using SOUND::VIEWS::WIRED::BUSES, SOUND::VIEWS::WIRED::TRACKS;

void tracked(Vector<Offer> &rows, const String &steering) {
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks) {
    if (track.root == steering || !GRAPH::rooted(track.root)) continue;
    const STRING::Hot directory = track.bus ? BUSES : TRACKS;
    rows.push_back(
      {.name = track.name,
       .from = directory,
       .takes = {KIND::AUDIO},
       .target = track.root,
       .among = directory});
  }
}

auto listed(const Offer &one, const Offer &other) -> Flag {
  if (one.among != other.among) return one.among < other.among;
  if (one.lane != other.lane) return one.lane < other.lane;
  if (one.name != other.name) return one.name < other.name;
  return one.reading < other.reading;
}

}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::before(const Offer &one, const Offer &other)
  -> Flag {
  if (one.from != other.from) return one.from < other.from;
  if (one.among != other.among) return one.among < other.among;
  if (one.name != other.name) return one.name < other.name;
  return one.lane < other.lane;
}

auto SOUND::VIEWS::WIRED::BROWSE::rostered(const String &filing)
  -> Vector<Offer> {
  Vector<Offer> rows;
  if (filing.empty()) return rows;
  ::tracked(rows, VIEWS::WIRED::steering());
  recorded(rows);
  surfaced(rows);
  std::erase_if(rows, [&](const Offer &row) {
    return row.from != filing && row.among != filing;
  });
  std::sort(rows.begin(), rows.end(), ::listed);
  return rows;
}

auto SOUND::VIEWS::WIRED::BROWSE::rows(const String &filing) -> Vector<Offer> {
  if (housed(filing)) return files(filing);
  const Vector<Offer> plugins = catalogued();
  const Vector<Offer> rows = rostered(filing);
  if (!planted(filing, plugins)) return rows;
  Vector<Offer> level = directories(filing, plugins);
  const Vector<Offer> shelf = files(filing);
  level.insert(level.end(), shelf.begin(), shelf.end());
  const Vector<Offer> held = under(filing, plugins);
  level.insert(level.end(), held.begin(), held.end());
  for (const Offer &row : started(filing)) level.push_back(row);
  level.insert(level.end(), rows.begin(), rows.end());
  return narrow(filing, level);
}

auto SOUND::VIEWS::WIRED::BROWSE::filed(const Offer &offer) -> String {
  return offer.among.empty() ? offer.from + WITHIN + SHELVES[offer.shelf]
                             : offer.among;
}

auto SOUND::VIEWS::WIRED::BROWSE::stated(const Offer &offer) -> String {
  return offer.reading.empty()
           ? std::format(
               "{} {} {}", voiced(offer.takes), INTO, voiced(offer.gives))
           : offer.reading;
}

auto SOUND::VIEWS::WIRED::BROWSE::spelled(const Vector<Whole> &kinds)
  -> String {
  String said;
  for (const Whole kind : kinds)
    said += (said.empty() ? "" : " ") + String(KIND::spoken(kind));
  return said.empty() ? String(NOTHING) : said;
}
