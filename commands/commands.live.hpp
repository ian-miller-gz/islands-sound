// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../control.hpp"

namespace SOUND::COMMANDS::LIVE {

void seated();

void loose(const Vector<Whole> &delivered);

void taken();

auto taking(const String &node) -> Flag;

void loosed();

}  // namespace SOUND::COMMANDS::LIVE
