// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <map>
#include <utility>

#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

using Seat = std::pair<Whole, Whole>;

struct Gathered {
  std::map<Seat, Vector<Edge>> struck;
  std::map<Whole, Vector<Edge>> governed;
  Map<Whole, Whole> channels;
};

auto noted(const Edge &edge) -> Flag {
  return edge.status == ON && edge.second != 0;
}

auto silent(const Vector<Edge> &edges) -> Flag {
  return std::ranges::none_of(edges, ::noted);
}

auto gathered(const Raw &raw) -> Gathered {
  Gathered held;
  for (const Edge &edge : raw.edges) {
    if (edge.status == ON || edge.status == OFF || edge.status == CONTROL)
      held.struck[{edge.track, edge.channel}].push_back(edge);
    if (edge.status != ON && edge.status != OFF)
      held.governed[edge.channel].push_back(edge);
  }
  std::erase_if(
    held.struck, [](const auto &row) { return ::silent(row.second); });
  for (auto &[channel, edges] : held.governed)
    std::ranges::stable_sort(edges, {}, &Edge::at);
  for (const auto &[seat, edges] : held.struck) ++held.channels[seat.first];
  return held;
}

auto filled(const Gathered &held) -> Flag {
  Whole rows = 0, notes = 0;
  for (const auto &[seat, edges] : held.struck) {
    notes += edges.size();
    const auto found = held.governed.find(seat.second);
    if (found != held.governed.end()) rows += found->second.size();
  }
  return held.struck.size() > WIDEST || notes > DENSEST || rows > FULLEST;
}

auto mapped(const File &file) -> Flag {
  return std::max(
           {file.tempos.size(), file.metres.size(), file.keys.size(),
            file.tags.size()}) > MARKED;
}

auto named(const Raw &raw, const Gathered &held, Whole track) -> String {
  const Lane &lane = raw.lanes[track];
  if (raw.format == 0 || held.channels.at(track) > 1) return {};
  return lane.name.empty() ? lane.instrument : lane.name;
}

}  // namespace

auto SOUND::MIDIFILE::parted(const Raw &raw, File &file) -> STRING::Hot {
  const Gathered held = ::gathered(raw);
  if (held.struck.empty()) return REFUSAL::EMPTY;
  if (::filled(held) || ::mapped(file)) return REFUSAL::LARGE;
  if (!raw.lanes.empty()) file.name = raw.lanes.front().name;
  for (const auto &[seat, edges] : held.struck) {
    const auto &[track, channel] = seat;
    Part part;
    part.name = ::named(raw, held, track);
    part.channel = channel;
    part.notes = notes(edges, raw.lanes[track].ends, raw.clock);
    if (const auto found = held.governed.find(channel);
        found != held.governed.end()) {
      part.turns = turns(found->second, raw.clock);
      part.choices = choices(found->second, raw.clock);
      part.bends = bends(found->second, raw.clock);
    }
    file.parts.push_back(std::move(part));
  }
  for (const Lane &lane : raw.lanes)
    file.length = std::max(file.length, raw.clock(lane.ends));
  return "";
}
