// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "wave.internal.hpp"

namespace SOUND::VIEWS::WAVE {

constexpr Float FLOOR = -60.0f;
constexpr Float RAISED = 1.0f;

struct Column {
  Float at = 0.0f, run = 0.0f;
  PEAKS::Peak peak;
  auto operator==(const Column &) const -> Flag = default;
};

struct Kept {
  Vector<Column> columns;
  Float deep = ORIGIN;
  Whole level = NONE;
  STRING::Hot ink = "";
};

auto level() -> Whole;
auto shaped(Float value, Whole level) -> Float;

void renew(Kept &kept, Float deep, Whole level);
void forget(Kept &kept, Whole count);
auto worn(const Kept &kept, Whole at, const Column &column) -> Flag;
void keep(Kept &kept, Whole at, const Column &column);

void rms(const Vector<Column> &columns, Float deep);

namespace SHED {

void rms();

}  // namespace SHED

}  // namespace SOUND::VIEWS::WAVE
