// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::TRANSPORT {

struct Place {
  Whole bar = 1, beat = 1, tick = 0;
};

auto beaten(const Metre &metre) -> Whole;

auto tempo(Whole pulse) -> Tempo;

auto framed(Whole pulses) -> Whole;

auto pulsed(Whole frames) -> Whole;

auto placed(Whole pulse) -> Place;

auto barred(Whole pulse) -> Span;

auto snapped(Whole pulse, Whole step) -> Whole;
auto floored(Whole pulse, Whole step) -> Whole;
auto ceiled(Whole pulse, Whole step) -> Whole;

}  // namespace SOUND::TRANSPORT
