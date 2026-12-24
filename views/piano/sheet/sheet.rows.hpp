// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.steps.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

constexpr Float SPACES = 32.0f;

constexpr Float TIGHT = -1.0f, SHUT = -2.0f;

auto spread(const Sheet &sheet, Whole bar, Flag inside, Float pull) -> Float;

namespace FENCE {
constexpr Float THICK = 0.45f, APART = 0.4f, DOTS = 0.45f, SPOT = 0.2f;
}

auto final(const Sheet &sheet, Whole bar) -> Flag;

auto reached(const Sheet &sheet, Whole bar) -> Float;

auto hollow(const Sheet &sheet, Whole bar) -> Flag;

struct Ends {
  Float before = 0.0f, after = 0.0f;
};

auto narrowed(const Sheet &sheet, Whole bar, const Ends &tight, Float pull)
  -> Ends;

auto total(const Sheet &sheet, const Row &row, Float pull) -> Float;

auto braced(const Sheet &sheet) -> Float;

auto inset(const Sheet &sheet, Float size) -> Float;

auto roomed(const Sheet &sheet, Whole first, Float size) -> Float;

struct Fit {
  Float size = 1.0f, pull = 0.0f;
};
auto fitted(const Sheet &sheet, const Row &row) -> Fit;

auto warned(const Sheet &sheet, const Row &row) -> Float;

auto seated(Sheet &sheet, Whole bar, Flag inside, Float pull, Float x) -> Float;

}  // namespace SOUND::VIEWS::ROLL::SHEET
