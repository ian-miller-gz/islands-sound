// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.marks.hpp"

namespace SOUND::VIEWS::WARP {

struct Axis {
  Float scale = 0.0f, crowd = 0.0f, pan = 0.0f, seen = 0.0f;
};

auto local(Float frame) -> Float;

auto dressed(Ladder ladder, const Axis &axis)
  -> Vector<GUI::SAC::LADDER::Mark>;

auto ruled(String (*stated)(Whole pulse), const Axis &axis)
  -> Vector<GUI::SAC::LADDER::Mark>;

auto stepped(const Axis &axis) -> Whole;

auto barred(Whole frame) -> Span;

auto snapped(Whole frame, Whole step) -> Whole;
auto floored(Whole frame, Whole step) -> Whole;
auto ceiled(Whole frame, Whole step) -> Whole;

auto carried(Whole at, Whole frames, Whole to) -> Whole;

}  // namespace SOUND::VIEWS::WARP
