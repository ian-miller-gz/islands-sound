// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "graph.browse.internal.hpp"

namespace SOUND::VIEWS::WIRED::BROWSE {

auto called(const String &path) -> String;

auto voiced(const Vector<Whole> &kinds) -> String;

}  // namespace SOUND::VIEWS::WIRED::BROWSE
