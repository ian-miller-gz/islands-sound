// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/stroke.hpp>

#include "../../arrangement.hpp"
#include "wave.placed.hpp"

namespace SOUND::VIEWS::WAVE {

struct Held {
  STRING::Hot act = "";
  Whole row = NONE;
  Clip was, now;
  Flag changed = false;
};

void hold(const Held &held);
auto held() -> const Held &;

auto stretching() -> Flag;

auto drawn() -> Vector<Clip>;

struct Source {
  const Clip &clip;
  Float pace = 1.0f;
};
auto source(const Clip &drawn) -> Source;
auto paced(const Source &source, Whole frames) -> Whole;
auto spread(const Source &source, Whole frames) -> Whole;

auto stroke() -> GUI::SAC::STROKE::Gesture;
auto travelled(const GUI::SAC::STROKE::Gesture &gesture) -> Float;

}  // namespace SOUND::VIEWS::WAVE
