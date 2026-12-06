// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID {

struct Trace {
  Whole track = 0, colour = NONE;
  Float at = 0.0f, run = 0.0f;
  auto operator==(const Trace &) const -> Flag = default;
};

struct Laid {
  Vector<Trace> traces;
  Whole tracks = 0;
  Float deep = 0.0f, zoom = 0.0f;
  auto operator==(const Laid &) const -> Flag = default;
};

auto survey(Float deep) -> Laid;

auto moved(const Laid &now, Flag fresh) -> Flag;

}  // namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP::LAID
