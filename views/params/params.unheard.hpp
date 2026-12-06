// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

auto deaf(const Row &row) -> Flag;

auto orphaned(const CONTROL::MAP::Binding &binding) -> Flag;

void unheard(SHELL::Session &session);

}  // namespace SOUND::VIEWS::RACK
