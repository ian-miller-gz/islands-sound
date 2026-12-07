// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/input.hpp>

#include "views.keys.hpp"

namespace SOUND::VIEWS::RAISED {

auto up() -> Flag;

auto owned(const Chord &chord) -> Flag;

auto owned(const INPUT::KEYS::Event &key) -> Flag;

void hold();

}  // namespace SOUND::VIEWS::RAISED
