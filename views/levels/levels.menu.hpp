// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "levels.internal.hpp"

namespace SOUND::VIEWS::LEVELS {

struct Offered {
  String id;
  Address address;
  String typed;
};

struct Act {
  STRING::Hot key = "";
  void (*act)(const Offered &on) = nullptr;
  auto (*shown)(const Offered &on) -> Flag = nullptr;
};

auto acts() -> const Vector<Act> &;

}  // namespace SOUND::VIEWS::LEVELS
