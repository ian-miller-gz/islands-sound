// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <sstream>

#include "../history.hpp"

namespace SOUND::SESSION {

auto standing(Edit &edit) -> ARRANGEMENT::TRACK::Lane *;

auto laned(const String &tag, std::istringstream &line, Edit &edit) -> Flag;

}  // namespace SOUND::SESSION
