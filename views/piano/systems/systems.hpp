// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../../score.hpp"
#include "../../views.hpp"

namespace SOUND::VIEWS::ROLL::SYSTEMS {

struct System {
  Whole first = 0, last = NONE;
  Float top = 0.0f, deep = 0.0f, wide = 0.0f;
};

struct Place {
  Whole system = 0;
  Float x = 0.0f, y = 0.0f;
};

struct Piece {
  Whole system = 0;
  Float from = 0.0f, to = 0.0f, top = 0.0f;
};

struct Bar {
  Whole at = 0, length = 0;
  auto operator==(const Bar &) const -> Bool = default;
};

struct Page {
  Float deep = 0.0f, density = 0.0f, zoom = 0.0f, wide = 0.0f, tall = 0.0f;
  Flag staffed = false, pitched = false;
  Whole reach = 0;
  Vector<Bar> bars;
  auto operator==(const Page &) const -> Bool = default;
};

struct Seen {
  Whole from = 0, to = 0;
};

struct Run {
  STRING::Hot style = "";
  Float deep = 0.0f, depth = 0.0f;
};

auto paged() -> Page;

auto broken(const Page &page) -> Vector<System>;

auto fit(Float tall) -> Float;

void hung(
  GUI::Handle page, const String &id, const Vector<Piece> &pieces,
  const Run &run);

auto placed(Whole pulses) -> Place;

auto timed(GUI::Position point) -> Whole;

auto cut(Whole from, Whole to) -> Vector<Piece>;

auto unwrapped(GUI::Position point) -> GUI::Position;

auto pitched(GUI::Position point) -> Whole;

void laid();

void systems(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ROLL::SYSTEMS

namespace SOUND::VIEWS::ROLL::SYSTEMS::GET {

auto systems() -> const Vector<System> &;

auto held(Float y) -> Whole;

auto deep() -> Float;

auto wrapped() -> Flag;

auto seen() -> Seen;

}  // namespace SOUND::VIEWS::ROLL::SYSTEMS::GET
