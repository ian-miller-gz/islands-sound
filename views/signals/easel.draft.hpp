// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "signals.plotted.hpp"

namespace SOUND::VIEWS::SIGNALS::DRAFT {

struct Node {
  Point point;
  Float kept = 0.0f;
  Float off = 0.0f;
};

auto stepped(Whole frame) -> Whole;

auto nodes() -> Vector<Node> &;

auto seated(Whole at) -> Node *;

void open(const GUI::Position &at);

void walk(const GUI::Position &to);

void span(const GUI::Position &from, const GUI::Position &to);

auto spans() -> Flag;

auto laid() -> Vector<Point>;

}  // namespace SOUND::VIEWS::SIGNALS::DRAFT
