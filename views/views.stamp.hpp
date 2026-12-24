// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"
#include "views.hpp"

namespace SOUND::VIEWS {

struct Stamp {
  Whole edits = NONE, nodes = NONE, clears = NONE;
  auto operator==(const Stamp &) const -> Flag = default;
};

auto stamped() -> Stamp;

}  // namespace SOUND::VIEWS
