// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../control.hpp"
#include "../history.hpp"

namespace SOUND::COMMANDS::LANDED {

constexpr STRING::Hot ACT = "take";
constexpr STRING::Hot NAMED = "take-{}";
constexpr STRING::Hot RESTORED = "restore";

void noted(const CONTROL::Take &take);

void curved(const CONTROL::Take &take);

void spared(const Edit &edit, Flag back);

}  // namespace SOUND::COMMANDS::LANDED
