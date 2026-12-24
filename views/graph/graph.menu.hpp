// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include <common.hpp>

namespace SOUND::VIEWS::WIRED::MENU {

struct Act {
  STRING::Hot label = "";
  void (*act)(const String &node) = nullptr;
  auto (*shown)(const String &node) -> Flag = nullptr;
  STRING::Hot tip = nullptr;
};

auto plugs() -> std::span<const Act>;
auto roots() -> std::span<const Act>;
auto entered(const String &root) -> Whole;

}  // namespace SOUND::VIEWS::WIRED::MENU
