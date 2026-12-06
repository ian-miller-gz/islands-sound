// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"

namespace SOUND::MASTER {

using Digest = Word;

struct Tally {
  Whole frames = 0;
  Whole rate = RATE;
  Whole channels = CHANNELS;
  Whole notes = 0;
  Digest digest = 0;
  Float step = 0.0f;
};

constexpr Float KNEE = 0.891f;

auto softened(Float sample) -> Float;

auto soften(Vector<Vector<Float>> &lanes) -> Whole;

auto bounce(Whole frames, Tally &out) -> Flag;
auto bounce(Whole from, Whole frames, Tally &out) -> Flag;

struct Source {
  String node;
  Whole out = NONE;
};

auto bounce(
  const Vector<Source> &sources, Whole from, Whole frames,
  Vector<Vector<Float>> &lanes) -> Flag;

namespace JOB {

auto begin(
  const Vector<Source> &sources, Whole from, Whole frames,
  const Vector<Tempo> &tempos) -> Flag;

auto standing() -> Flag;

auto made() -> Whole;

void cancel();

auto ended(Vector<Vector<Float>> &lanes, Flag &whole) -> Flag;

void close();

}  // namespace JOB

}  // namespace SOUND::MASTER
