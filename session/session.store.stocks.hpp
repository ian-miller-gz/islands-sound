// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <sstream>

#include "../inventory.hpp"

namespace SOUND::SESSION {

namespace TAG {
constexpr STRING::Hot EVENT = "i";
}  // namespace TAG

auto written(const Inventory &pool) -> String;
void hung(const String &tag, std::istringstream &line, Stock &stock);
auto spoken(const String &tag) -> Flag;

}  // namespace SOUND::SESSION
