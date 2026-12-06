// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/graphics/backend/passes.hpp>

#include "views.hpp"

namespace SOUND::VIEWS {

auto drawn(const GFX::Viewport &viewport) -> GFX::Pass;

void draw(const GFX::Viewport &viewport);

}  // namespace SOUND::VIEWS
