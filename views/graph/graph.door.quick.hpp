// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::WIRED::QUICK {

struct Rows {
  Vector<String> names, kinds;
};

auto rows() -> Rows;

}  // namespace SOUND::VIEWS::WIRED::QUICK
