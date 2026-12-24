// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../timeline.hpp"
#include "boxes.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void fades(const Vector<Box> &stand);
void fades(SHELL::Session &session);

auto handed(const Box &box) -> const SOUND::ARRANGEMENT::TRACK::LANE::Clip *;

auto heard(const Box &box) -> SOUND::ARRANGEMENT::TRACK::LANE::Clip;

}  // namespace SOUND::VIEWS::ARRANGEMENT
