// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.internal.hpp"

namespace SOUND::VIEWS::WIRED {

auto wired(const String &node) -> STRING::Hot;

auto first(const Vector<Port> &ports, Whole kind) -> Whole;

auto held(const String &node) -> const Node &;

auto fed(const String &from, Whole out, const String &plug) -> Vector<Wire>;

auto end(const String &plug, Whole kind, Whole out) -> String;

auto laned(const Node &root, Whole kind) -> Whole;

}  // namespace SOUND::VIEWS::WIRED
