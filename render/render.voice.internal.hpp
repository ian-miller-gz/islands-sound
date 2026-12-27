// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/audio.hpp>
#include <threads.hpp>

#include "../graph.hpp"
#include "../pace.hpp"
#include "../score.hpp"
#include "render.voice.hpp"

namespace SOUND::RENDER::VOICE {

inline String clock;
inline Whole width = CHANNELS;
inline Whole lane = 0;

inline String wanted;
inline Route route;

auto named(const Node &node) -> const String &;

auto routed(const Node &node) -> AUDIO::OUTPUT::Device;

auto paired(const Node &node) -> Whole;
inline Whole granted = 0;
inline THREADS::Shared<Whole> begun{0};
inline THREADS::Shared<Whole> ended{0};
inline THREADS::Shared<Whole> torn{0};
inline THREADS::Shared<Whole> underruns{0};

struct Call {
  Whole head = 0;
  Whole previous = 0;
  Whole made = 0;
  Whole ended = 0;
};

inline Call call;

inline Whole ahead = 0;

inline PACE::Line line;

void paced(Whole frames);

auto pulled(AUDIO::Sample *into, Whole frames, void *) -> Whole;

}  // namespace SOUND::RENDER::VOICE

namespace SOUND::RENDER::LOAD {

constexpr Whole NANO = 1000000000;
constexpr Whole PARTS = 10000;
constexpr Whole PERCENT = 100;
constexpr Whole LATE = PARTS;
constexpr Integer WEIGHT = 64;

struct Reading {
  Whole calls = 0;
  Whole late = 0;
  Whole worst = 0;
  Whole mean = 0;
};

void count(Whole spent, Whole frames);

void reset();

auto reading() -> Reading;

}  // namespace SOUND::RENDER::LOAD

namespace SOUND::RENDER::ONSET {

constexpr Float FLOOR = 0.01f;
constexpr Whole ONSETS = 64;

struct Ring {
  Vector<Whole> stamps = Vector<Whole>(ONSETS);
  THREADS::Shared<Whole> written{0};
  Whole read = 0;
};

inline Ring sounded;
inline Ring placed;

auto due(Whole frame) -> Whole;

void stamp(Ring &ring, Whole at);

void heard(const AUDIO::Sample *into, Whole made, Whole run);

auto taken(Ring &ring) -> Vector<Whole>;

}  // namespace SOUND::RENDER::ONSET
