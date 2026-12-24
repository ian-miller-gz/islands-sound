// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../lane/lane.mark.hpp"

namespace SOUND::VIEWS::ROLL {

struct Span {
  Whole stock = NONE, opens = 0, closes = 0;
  String name;
  Whole turns = 0;
};
auto spans() -> Vector<Span>;

auto turned(const LANE::Clip &span) -> Whole;

auto barred() -> Whole;

auto opened(Whole frames) -> Whole;

}  // namespace SOUND::VIEWS::ROLL
