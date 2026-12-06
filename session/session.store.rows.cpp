// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "session.store.internal.hpp"
#include "session.store.span.hpp"

using namespace SOUND;

void SOUND::SESSION::hung(
  const String &tag, std::istringstream &line, ARRANGEMENT::Track &track) {
  if (hush(tag, track)) {
  } else if (tag == "b") {
    track.bus = true;
  } else if (tag == "k") {
    track.root = rest(line);
  } else if (tag == "c") {
    line >> track.colour;
  } else if (tag == "l") {
    ARRANGEMENT::TRACK::Lane lane;
    line >> lane.kind;
    lane.name = rest(line);
    lane.channel = ARRANGEMENT::TRACK::LANE::UNSTATED;
    track.lanes.push_back(lane);
  } else if (tag == CHANNELLED) {
    if (!track.lanes.empty()) channel(line, track.lanes.back());
  } else if (tag == "m") {
    if (!track.lanes.empty()) track.lanes.back().map = rest(line);
  } else if (!track.lanes.empty()) {
    hung(tag, line, track.lanes.back());
  }
}

auto SOUND::SESSION::written(const Vector<String> &recents) -> String {
  String text;
  for (const String &plugin : recents) text += std::format("r {}\n", plugin);
  return text;
}

void SOUND::SESSION::taken(
  const String &text, Vector<String> &recents, Vector<Husk> &husks) {
  std::istringstream lines(text);
  Whole at = 0;
  for (String held; std::getline(lines, held); ++at) {
    std::istringstream line(held);
    String tag;
    line >> tag;
    if (tag == "r")
      recents.push_back(rest(line));
    else
      husked(held, at, husks);
  }
}

void SOUND::SESSION::taken(
  const String &text, Arrangement &tracks, Vector<Husk> &husks) {
  std::istringstream lines(text);
  Whole at = 0;
  for (String held; std::getline(lines, held); ++at) {
    std::istringstream line(held);
    String tag;
    line >> tag;
    if (tag == "t") {
      ARRANGEMENT::Track track;
      track.name = rest(line);
      tracks.tracks.push_back(track);
    } else if (
      tag == "b" || tag == "k" || tag == "c" || tag == "l" || tag == "m" ||
      tag == "p" || tag == "o" || tag == CHANNELLED || tag == FORCED ||
      hangs(tag) || hushes(tag)) {
      if (!tracks.tracks.empty()) hung(tag, line, tracks.tracks.back());
    } else {
      husked(held, at, husks);
    }
  }
}

void SOUND::SESSION::taken(
  const String &text, Inventory &pool, Vector<Husk> &husks) {
  std::istringstream lines(text);
  Whole at = 0;
  for (String held; std::getline(lines, held); ++at) {
    std::istringstream line(held);
    String tag;
    line >> tag;
    if (tag == "c") {
      Stock stock;
      line >> stock.kind;
      stock.name = rest(line);
      pool.stocks.push_back(stock);
    } else if (spoken(tag)) {
      if (!pool.stocks.empty()) hung(tag, line, pool.stocks.back());
    } else {
      husked(held, at, husks);
    }
  }
}
