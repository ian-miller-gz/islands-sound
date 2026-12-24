// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <span>

#include "views.keys.hpp"

namespace SOUND::VIEWS::FILE {

constexpr STRING::Hot PRUNE = "file.prune";

struct Act {
  STRING::Hot key = "";
  void (*act)() = nullptr;
  VIEWS::Chord chord;
  STRING::Hot name = "";
};

auto acts() -> std::span<const Act>;

}  // namespace SOUND::VIEWS::FILE
