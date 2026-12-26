// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/midi.hpp>

#include "../graph.hpp"

namespace SOUND::RENDER::LIVE {

constexpr Whole ROOM = 64;

constexpr Whole ENTRIES = GRAPH::SLOTS;

struct Entry {
  const GRAPH::Stand *stand = nullptr;
  Whole out = NONE;
  AUDIO::PLUGIN::Event edge;
  Flag leads = false;
};

struct List {
  Whole size = 0;
  Entry entries[ENTRIES];
};

void drain(Whole frames);

void spend();

void give(Vector<AUDIO::PLUGIN::Event> &into, Whole node, Whole frames);

void give(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out,
  Whole frames);

void count();

struct Reading {
  Whole direct = 0;
  Whole handed = 0;
};

auto read() -> Reading;

void route(
  const GRAPH::ROUTES::Table &table, const MIDI::Message &message, Whole kind,
  Whole frames);

void settle(Whole frames);

void settle(List &list, Whole frames);

auto admitted(const GRAPH::ROUTES::Route &route, const MIDI::Message &message)
  -> Flag;

auto hold(const GRAPH::ROUTES::Table &table, const MIDI::Message &message)
  -> Flag;

void release(
  const GRAPH::ROUTES::Table &table, const MIDI::Message &message,
  Whole frames);

void pedal(
  const GRAPH::ROUTES::Table &table, const MIDI::Message &message,
  Whole frames);

void raised(const GRAPH::ROUTES::Table &table, Whole arrived, Whole frames);

void followed(const MIDI::Message &message, Whole kind);

void ended(const GRAPH::ROUTES::Table &table, Whole frames);

void caught(const GRAPH::ROUTES::Table &table, Whole drained, Whole frames);

}  // namespace SOUND::RENDER::LIVE
