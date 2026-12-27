// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common/types.hpp>

namespace SOUND::RENDER::VOICE {

constexpr Whole SIZES[] = {64, 128, 256, 512, 1024};

constexpr Whole RESTING = 256;

struct Blocks {
  Whole begun = 0;
  Whole ended = 0;
  Whole torn = 0;
  Whole underruns = 0;
};

auto blocks() -> Blocks;

auto standing() -> Flag;

auto due() -> Flag;

struct Sight {
  Whole instant = 0, lag = 0;
};

auto sight(Whole made) -> Sight;

auto heard(Whole made) -> Whole;

auto lent() -> Flag;
void lend(Flag on);

void claim();

void drop();

void prefer(const String &device);

struct Route {
  String asked, taken;
};

auto routes() -> Route;

auto tend() -> Flag;

auto system(const String &name) -> Status;

auto buffer(Whole frames) -> Status;

}  // namespace SOUND::RENDER::VOICE
