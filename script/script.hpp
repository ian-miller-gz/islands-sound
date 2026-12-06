// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"
#include "../plugin.hpp"

namespace SOUND::SCRIPT {

constexpr STRING::Hot NAME = "script";
constexpr STRING::Hot LINE = ";";

auto executor(const String &node) -> Flag;
auto lines(const String &node) -> Vector<String>;
auto write(const String &node, const String &text) -> Flag;

}  // namespace SOUND::SCRIPT
