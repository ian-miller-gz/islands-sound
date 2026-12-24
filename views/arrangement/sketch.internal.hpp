// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../peaks.hpp"
#include "boxes.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

struct Pip {
  Float at = 0.0f, run = 0.0f, down = 0.0f, deep = 0.0f;
};

auto pips(const Box &box) -> Vector<Pip>;

void sketch(const Vector<Box> &stand);
void sketch(SHELL::Session &session);

auto stocked(const Box &box, Whole frames) -> Whole;

namespace SHED {
void sketch();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ARRANGEMENT

namespace SOUND::VIEWS::ARRANGEMENT::SKETCH {

constexpr Float TICK = 0.006f;
constexpr Float LINE = 0.02f;
constexpr Float HEAD = 0.28f;
constexpr Float FOOT = 0.12f;
constexpr Float ROOM = 1.0f - HEAD - FOOT;
constexpr Float HALF = 0.5f;

constexpr Whole WAVES = 192;
constexpr Whole PASSES = 8;

struct Source {
  const Take &take;
  const PEAKS::Level &level;
  Whole carried = 0, window = 0;
};

struct Column {
  Whole reads = 0, run = 0;
  Flag end = false;
};

auto loud(const Source &source, const Column &column) -> Float;

auto waves(const Box &box, const Take &take) -> Vector<Pip>;

auto covered(const Box &box) -> Whole;

}  // namespace SOUND::VIEWS::ARRANGEMENT::SKETCH
