// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::WEIGHTS {

auto snapped(Float face) -> Float;

auto whole(Float face) -> Float;

constexpr Float HAIR = 0.5f;

auto hair() -> Float;

}  // namespace SOUND::VIEWS::WEIGHTS
