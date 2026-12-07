// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <island/audio.hpp>
#include <island/midi.hpp>

#include "../../control.hpp"
#include "../../text.hpp"
#include "graph.browse.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;
using SOUND::VIEWS::WIRED::HEARD, SOUND::VIEWS::WIRED::INPUTS,
  SOUND::VIEWS::WIRED::NOTED, SOUND::VIEWS::WIRED::SINKS,
  SOUND::VIEWS::WIRED::SOURCES;

struct Way {
  STRING::Hot whole, pair;
};

constexpr Way INWARD = {"graph.browse.reading.in", "graph.browse.reading.ins"};
constexpr Way OUTWARD = {
  "graph.browse.reading.out", "graph.browse.reading.outs"};
constexpr STRING::Hot LANE = "graph.browse.reading.lane";
constexpr STRING::Hot HEARS = "graph.browse.reading.hears";
constexpr STRING::Hot SPEAKS = "graph.browse.reading.speaks";

void paired(
  Vector<Offer> &rows, STRING::Hot directory, const String &name,
  Whole channels, Whole rate, const Way &way) {
  rows.push_back(
    {.name = name,
     .from = directory,
     .among = directory,
     .reading = TEXT::fill(way.whole, channels, rate),
     .device = name});
  for (Whole lane = 2; lane + 1 < std::min(channels, AUDIO::LANES); lane += 2)
    rows.push_back(
      {.name = std::format("{}-{}", lane + 1, lane + 2),
       .from = directory,
       .among = String(directory) + WITHIN + name,
       .reading = TEXT::fill(way.pair, lane + 1, lane + 2),
       .lane = lane,
       .device = name});
}

}  // namespace

void SOUND::VIEWS::WIRED::BROWSE::recorded(Vector<Offer> &rows) {
  const CONTROL::Input choice = CONTROL::chosen();
  for (const AUDIO::INPUT::Device &device : CONTROL::inputs()) {
    rows.push_back(
      {.name = device.name,
       .from = INPUTS,
       .among = INPUTS,
       .reading = TEXT::fill(::INWARD.whole, device.channels, device.rate)});
    if (device.name != choice.device) continue;
    for (Whole lane = 0; lane < device.channels; ++lane)
      rows.push_back(
        {.name = std::to_string(lane),
         .from = INPUTS,
         .among = String(INPUTS) + WITHIN + device.name,
         .reading = TEXT::fill(::LANE, lane, device.channels),
         .lane = lane});
  }
}

void SOUND::VIEWS::WIRED::BROWSE::surfaced(Vector<Offer> &rows) {
  for (const AUDIO::INPUT::Device &device : AUDIO::INPUT::GET::devices())
    ::paired(
      rows, SOURCES, device.name, device.channels, device.rate, ::INWARD);
  for (const AUDIO::OUTPUT::Device &device : AUDIO::OUTPUT::GET::devices())
    ::paired(rows, SINKS, device.name, device.channels, device.rate, ::OUTWARD);
  for (const MIDI::Device &device : MIDI::GET::devices()) {
    rows.push_back(
      {.name = device.name,
       .from = HEARD,
       .among = NOTED,
       .reading = TEXT::get(::HEARS),
       .device = device.name});
    rows.push_back(
      {.name = device.name,
       .from = NOTED,
       .among = NOTED,
       .reading = TEXT::get(::SPEAKS),
       .device = device.name});
  }
}
