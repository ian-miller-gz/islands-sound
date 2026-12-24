// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/window.hpp>

#include "views.axis.hpp"
#include "views.hpp"

auto SOUND::VIEWS::AXIS::scaled(const Axis &axis) -> Float {
  return GUI::NGA::GET::zoom(document(), axis.board.c_str()).value;
}

auto SOUND::VIEWS::AXIS::west(const Axis &axis) -> Float {
  return GUI::NGA::GET::pan(document(), axis.board.c_str()).x;
}

auto SOUND::VIEWS::AXIS::window(const Axis &axis) -> Float {
  const GUI::Handle page = document();
  return GUI::SAC::WINDOW::seen(
           GUI::GET::measured(page, axis.board.c_str()),
           GUI::NGA::GET::zoom(page, axis.board.c_str()))
    .w;
}

auto SOUND::VIEWS::AXIS::opened(const Axis &axis) -> Whole {
  return framed(west(axis), axis.grain);
}

auto SOUND::VIEWS::AXIS::seen(const Axis &axis) -> Span {
  const Float wide = window(axis);
  if (wide <= 0.0f) return {};
  const Float from = std::max(west(axis), 0.0f);
  return {framed(from, axis.grain), framed(from + wide, axis.grain)};
}

auto SOUND::VIEWS::AXIS::placed(const Axis &axis, Whole frames) -> Float {
  return (across(frames, axis.grain) - west(axis)) * scaled(axis);
}

auto SOUND::VIEWS::AXIS::reached(const Axis &axis, Float place) -> Whole {
  return framed(place / scaled(axis) + west(axis), axis.grain);
}

auto SOUND::VIEWS::AXIS::warped(const Axis &axis, Float crowd) -> WARP::Axis {
  const Float grain = Float(axis.grain);
  return {
    scaled(axis) / grain, crowd, west(axis) * grain, window(axis) * grain};
}
