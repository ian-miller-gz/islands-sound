// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../arrangement.hpp"
#include "../master.hpp"
#include "../timeline.hpp"
#include "diagnosis.hpp"

namespace SOUND::DIAGNOSIS {

constexpr Whole LONGEST = RATE * 10;

constexpr Float FAINTEST = 0.001f;

struct Spot {
  Whole node = NONE, out = NONE;
  auto operator==(const Spot &) const -> Flag = default;
};

struct Voice {
  Whole track = NONE, lane = NONE, placement = NONE;
  Span span;
};

auto held(Whole node) -> const Node &;

auto entered(const String &root) -> Whole;

auto named(const Node &node) -> String;
auto named(Whole track) -> String;
auto named(Whole track, Whole lane) -> String;

auto gives(const Node &node) -> Flag;
auto takes(const Node &node) -> Flag;

auto sounds(Whole track, Whole lane) -> Flag;

auto sourced(Voice &voice) -> Cause;

void owe(const Voice &voice);

auto awaited() -> Flag;

auto wait(const Vector<TIMELINE::Placed> &clips) -> Flag;

void leave();

auto recorded(
  Voice &voice, const ARRANGEMENT::TRACK::LANE::Clip &clip, const Take &take)
  -> Cause;

auto clipped(
  const Voice &voice, STRING::Hot key,
  const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Cause;

auto hushed(Whole track, Whole lane) -> Cause;

auto looped(const Voice &voice) -> Cause;

auto floored(const Node &node, const Span &span) -> Cause;

auto blocked(const Spot &spot, const Span &span) -> Cause;

auto onward(const Spot &spot) -> Vector<Spot>;

auto reached(const Spot &start, const Span *span = nullptr) -> Vector<Spot>;

auto among(const Vector<Spot> &spots, Whole node) -> Flag;

auto crossed(const Spot &start, Whole goal, const Span &span) -> Cause;

auto uncabled(const Vector<Spot> &came) -> Cause;

auto unplayed(const Vector<Spot> &came) -> Cause;

auto joining(Cause cause, const Wire &wire) -> Cause;

auto first(const Vector<Port> &ports, Whole kind) -> Whole;

auto voiced(Whole track) -> Vector<Voice>;

auto traced(Voice &voice) -> Cause;

auto weighed(const Vector<Voice> &voices, Voice &heard) -> Cause;

auto fed(Whole node, Voice &heard) -> Cause;

auto judged(const Subject &subject, Voice &voice) -> Cause;

auto hub(const Subject &subject) -> Whole;

struct Probe {
  Vector<MASTER::Source> sources;
  Whole node = NONE;
};

auto probed(const Subject &subject, const Voice &voice) -> Vector<Probe>;

auto measure(const Subject &subject, const Voice &voice) -> Cause;

auto measured(Cause &cause) -> Flag;

auto loudest(const Vector<Vector<Float>> &lanes) -> Float;

auto audible(const String &name, Float own, Float master, Flag stood) -> Cause;

auto outrun() -> Flag;

void abandon();

auto silenced(const Node &node, const Voice &voice) -> Cause;

}  // namespace SOUND::DIAGNOSIS
