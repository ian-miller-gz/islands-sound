// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../../score.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr Float SEATED = 1.0f;
constexpr Float HELD = 3.0f;

constexpr Float LOOSE = 2.0f;

struct Pip {
  Whole stock = NONE, index = NONE, pitch = 0, at = 0, length = 0;
  Whole track = NONE;
  auto operator==(const Pip &) const -> Bool = default;
};

auto chosen(GUI::Handle page) -> Vector<Whole>;

auto plates() -> const Vector<Pip> &;

auto pips() -> const Vector<Pip> &;

void seat(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Pip> &shown);

auto wide(Whole length) -> Float;

void follow(const Vector<Pip> &landed);

auto chosen(const Vector<Pip> &pips) -> Vector<Pip>;

namespace SHED {
void plates();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
