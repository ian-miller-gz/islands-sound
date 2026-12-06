// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../graph.hpp"

namespace SOUND::VIEWS::WIRED {

auto dressed(const Node &node) -> String;

auto surfaced(const Node &node) -> Flag;

auto dotted(const Node &node) -> Flag;

auto subtitled(const Node &node) -> String;

auto said(const Node &node) -> String;
void ran(const String &box, const Node &node);
void gated(const String &box, const Node &node);
void ran();
void unworn(const String &box);

}  // namespace SOUND::VIEWS::WIRED
