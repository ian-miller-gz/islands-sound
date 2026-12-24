// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.warp.hpp"

namespace SOUND::VIEWS {

struct Axis {
  String board;
  Whole grain = 1;
};

}  // namespace SOUND::VIEWS

namespace SOUND::VIEWS::AXIS {

constexpr auto across(Whole frames, Whole grain) -> Float {
  return Float(frames) / Float(grain);
}

constexpr auto framed(Float across, Whole grain) -> Whole {
  return across <= 0.0f ? 0 : Whole(across * Float(grain));
}

auto scaled(const Axis &axis) -> Float;
auto west(const Axis &axis) -> Float;
auto window(const Axis &axis) -> Float;

auto opened(const Axis &axis) -> Whole;

auto seen(const Axis &axis) -> Span;

auto placed(const Axis &axis, Whole frames) -> Float;
auto reached(const Axis &axis, Float place) -> Whole;

auto warped(const Axis &axis, Float crowd) -> WARP::Axis;

}  // namespace SOUND::VIEWS::AXIS
