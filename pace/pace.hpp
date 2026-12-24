// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads/shared.hpp>

#include "../score.hpp"

namespace SOUND::PACE {

constexpr Whole SECOND = 1'000'000'000;

auto instant() -> Whole;

auto framed(Whole instant) -> Whole;

struct Line {
  THREADS::Shared<Whole> low{NONE};
  Whole here = NONE, before = NONE, opened = 0;
};

void clear(Line &line);

void told(Line &line, Whole instant, Whole count);

auto count(const Line &line, Whole framed) -> Whole;

auto due(const Line &line, Whole count) -> Whole;

}  // namespace SOUND::PACE
