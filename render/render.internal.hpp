// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "render.hpp"
#include "render.hush.hpp"

namespace SOUND::RENDER {

auto worded(Whole track, Whole lane, Whole number, Float value) -> Float;

struct Wave {
  Vector<Vector<AUDIO::PLUGIN::Sample>> lanes;
  Vector<Vector<Vector<AUDIO::PLUGIN::Sample>>> ins;
  Vector<AUDIO::PLUGIN::Event> events;
  Vector<Vector<AUDIO::PLUGIN::Event>> outs;
  Vector<Vector<Vector<AUDIO::PLUGIN::Sample>>> pours;
  Whole restored = 0;
  Tally tally;
  Whole fed = NONE;
  Vector<Vector<Float>> gains;
  Vector<Vector<Float>> sent;
  Flag turned = false;
  HUSH::Rest rest;
};

struct Pass {
  Walk walk;
  Whole frames = 0;
  Flag jumped = false;
  Flag swapped = false;
  Whole stated = 0;
  Whole risen = NONE;
};

struct Leg {
  Whole start = 0;
  Whole offset = 0;
  Whole frames = 0;
};

constexpr Whole LEGS = 2;

auto legs(const Walk &walk, Whole frames, Leg (&out)[LEGS]) -> Whole;

void laid(
  const Vector<Excerpt> &excerpts, Whole channel, const Pass &pass,
  const Leg &leg, Flag round, Vector<AUDIO::PLUGIN::Sample> &into);

constexpr Whole EVENTS = 1024;

inline void ordered(Vector<AUDIO::PLUGIN::Event> &events) {
  for (Whole at = 1; at < events.size(); ++at) {
    const AUDIO::PLUGIN::Event held = events[at];
    Whole place = at;
    for (; place > 0 && held.offset < events[place - 1].offset; --place)
      events[place] = events[place - 1];
    events[place] = held;
  }
}

auto carried() -> Vector<Wave> &;

auto delivery() -> Whole &;

auto side(const Node &node, Whole in) -> Flag;

inline auto still(const Wave &wave, const Node &node, Whole out) -> Flag {
  return node.outs[out].bypassed ||
         (out < wave.rest.outs.size() && wave.rest.outs[out]);
}

inline auto mute(const Wave &given, const Node &source, const Node &sink)
  -> Flag {
  return source.seat == Node::ROOT && given.rest.whole &&
         sink.seat != Node::RECORD;
}

inline auto deaf(const Wave &wave, const Node &sink, Whole kind) -> Flag {
  return sink.seat == Node::ROOT && wave.rest.whole && kind != KIND::AUDIO;
}

void gather(Whole node, const Pass &pass);

void rooted(Whole node, const Pass &pass);

void stamped(Vector<AUDIO::PLUGIN::Event> &out, const Port &port);

void inherited(Whole channel, Vector<AUDIO::PLUGIN::Event> &made);

namespace GET {

auto channel(const Vector<AUDIO::PLUGIN::Event> &events, Whole kept) -> Whole;

}  // namespace GET

void own(Wave &wave, Whole node, const Pass &pass);

auto stated(const Pass &pass) -> Whole;

void told(Wave &wave, Whole node, const Pass &pass);

void pour(Wave &wave, Whole node, const Pass &pass);

namespace WRAP {

auto opened(const Walk &walk, Whole frames, Flag jumped) -> Whole;

auto gain(const Pass &pass, Whole start, Whole frame, Flag turned) -> Float;

void forget();

}  // namespace WRAP

namespace LATE {

auto arrived() -> Whole;

void known();

void opened(Whole frames);

auto gain(Whole entry, Whole frame) -> Float;

auto rising(Whole entry) -> Flag;

}  // namespace LATE

void supply();

namespace STRUCK {

void struck(const String &root, Whole out, const AUDIO::PLUGIN::Event &edge);

void cut(
  const String &root, Whole out, Whole at, Vector<AUDIO::PLUGIN::Event> &into);

void sounded(
  const String &root, Whole out, const Vector<AUDIO::PLUGIN::Event> &events);

void silenced(
  const String &root, Whole out, Vector<AUDIO::PLUGIN::Event> &into);

void swapped(
  const String &root, Whole out, Whole start,
  Vector<AUDIO::PLUGIN::Event> &into);

void chased(
  const String &root, Whole out, Whole start, Whole at,
  Vector<AUDIO::PLUGIN::Event> &into);

auto jumped(const Walk &walk, Whole frames) -> Flag;

}  // namespace STRUCK

auto threading() -> Flag;

auto claims() -> Vector<String>;

auto shifted() -> Flag;

auto overridden(const TIMELINE::Sent &edge) -> Flag;

auto sustained(
  Vector<TIMELINE::Sounding> notes, const Vector<TIMELINE::Sent> &turns,
  Whole ends) -> Vector<TIMELINE::Sounding>;

void rested(const Vector<String> &claims);

void rest();

void released();

auto threaded() -> Whole &;

auto moved() -> Whole;

namespace TAP {

void adopt();

void fed(const Walk &walk, Whole frames);

}  // namespace TAP

}  // namespace SOUND::RENDER
