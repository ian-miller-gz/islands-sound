// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND {

#ifdef NDEBUG
inline constexpr Flag COUNTED = false;
#else
inline constexpr Flag COUNTED = true;
#endif

}  // namespace SOUND
