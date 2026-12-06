// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::WIRED {

struct Cable {
  Whole out = NONE, in = NONE;
  String node, style, label;
};

namespace GET {

auto cables(GUI::Handle page) -> Vector<Cable>;

}  // namespace GET

}  // namespace SOUND::VIEWS::WIRED
