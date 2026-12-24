// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "boxes.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void notches(const Vector<Box> &stand);
void notches(SHELL::Session &session);

auto marks(const Box &box) -> Vector<Whole>;

namespace SHED {
void notches();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ARRANGEMENT
