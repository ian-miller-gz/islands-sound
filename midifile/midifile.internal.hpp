// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "midifile.hpp"
#include "midifile.wire.hpp"

namespace SOUND::MIDIFILE {

struct Cursor {
  const Vector<Byte> &bytes;
  Whole at = 0, end = 0;
  Flag torn = false;
};

auto byte(Cursor &cursor) -> Whole;
auto number(Cursor &cursor, Whole width) -> Whole;
auto varied(Cursor &cursor) -> Whole;
auto tagged(Cursor &cursor, STRING::Hot tag) -> Flag;

struct Edge {
  Whole at = 0, track = 0, channel = 0, status = 0, first = 0, second = 0;
};

struct Lane {
  String name, instrument;
  Whole port = 0, ends = 0;
};

struct Clock {
  Whole pulses = 0, over = 0;
  auto operator()(Whole tick) const -> Whole;
};

struct Raw {
  Whole format = 0, count = 0;
  Clock clock;
  Vector<Lane> lanes;
  Vector<Edge> edges;
};

auto headed(Cursor &cursor, Raw &raw, File &file) -> STRING::Hot;

auto walked(Cursor &cursor, Raw &raw, File &file) -> STRING::Hot;

void noted(Cursor &body, Whole kind, Whole tick, Raw &raw, File &file);

auto parted(const Raw &raw, File &file) -> STRING::Hot;

void settled(File &file);

auto notes(const Vector<Edge> &edges, Whole ends, const Clock &clock)
  -> Vector<Note>;

auto bends(const Vector<Edge> &edges, const Clock &clock) -> Vector<Turn>;
auto turns(const Vector<Edge> &edges, const Clock &clock) -> Vector<Turn>;
auto choices(const Vector<Edge> &edges, const Clock &clock) -> Vector<Choice>;

auto spelled(const String &text) -> String;

struct Signature {
  Integer sharps = 0;
  Flag minor = false;
};

auto keyed(const Signature &signature) -> Key;

auto signature(const Key &key) -> Signature;

}  // namespace SOUND::MIDIFILE
