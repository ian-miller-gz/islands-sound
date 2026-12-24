// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"
#include "../history.hpp"
#include "../midifile.hpp"
#include "../timeline.hpp"
#include "commands.song.hpp"

namespace SOUND::COMMANDS::SONG {

constexpr Whole VOLUME = 7, PAN = 10, EXPRESSION = 11;
constexpr Float VOICED = 100.0f, CENTRED = 64.0f, OPEN = 127.0f;

constexpr STRING::Hot BEND = "Bend", KIT = "kit";

struct Laying {
  Whole frame = 0, base = 0, zero = 0, length = 0;
  Edit edit;
  auto framed(Whole at) const -> Whole;
};

struct Strip {
  Whole track = NONE;
  String root;
  Flag stood = false;
  Vector<Whole> lanes;
  Vector<String> nodes;
  Vector<Wire> wires;
};

auto bare() -> Flag;

void stated(Edit &edit, STRING::Hot fact, const String &at, const String &now);

void mapped(const MIDIFILE::File &file, Laying &laying);
void marked(const MIDIFILE::File &file, Laying &laying);
void retimed(MIDIFILE::File &file, const Laying &laying);

auto stripped(const String &name, Laying &laying) -> Strip;
auto laned(Strip &strip, Whole kind) -> Whole;
auto empty(const ARRANGEMENT::TRACK::Lane &lane) -> Flag;
void aimed(
  const Strip &strip, Whole lane, const String &node, const String &name,
  Edit &edit);
void placed(
  const Strip &strip, Whole lane, const String &name, const Stock &content,
  const Laying &laying);
void recorded(const Strip &strip, Laying &laying);

auto called(const MIDIFILE::Part &part) -> String;
auto voiced(const MIDIFILE::Part &part) -> STRING::Hot;

void written(
  Strip &strip, const MIDIFILE::Part &part, const String &name, Laying &laying);
void seated(Strip &strip, const MIDIFILE::Part &part, Laying &laying);

void driven(
  Strip &strip, const Address &address, const Vector<Turn> &course,
  Laying &laying);
void driven(
  Strip &strip, const String &node, STRING::Hot name,
  const Vector<Turn> &course, Laying &laying);

auto levelled(const Vector<Turn> &turns) -> Vector<Turn>;
auto panned(const Vector<Turn> &turns) -> Vector<Turn>;
auto bent(const Vector<Turn> &bends) -> Vector<Turn>;

auto volumed(Float decibels) -> Float;
auto centred(Float pan) -> Float;

}  // namespace SOUND::COMMANDS::SONG
