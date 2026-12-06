// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.browse.internal.hpp"

namespace SOUND::VIEWS::WIRED::BROWSE {

constexpr STRING::Hot STARTERS = "starters";

auto started(const String &filing) -> Vector<Offer>;

}  // namespace SOUND::VIEWS::WIRED::BROWSE
