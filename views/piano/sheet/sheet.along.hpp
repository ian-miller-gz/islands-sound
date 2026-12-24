// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

struct Post {
  Whole at = 0;
  Float x = 0.0f;
};

auto closed(const Sheet &sheet, Whole bar) -> Post;
auto following(const Sheet &sheet, const Row &row, Whole bar) -> Post;

auto stretched(const Sheet &sheet, Whole bar, const Post &close, Whole pulse)
  -> Float;
auto read(const Sheet &sheet, Whole bar, const Post &close, Float x) -> Whole;

}  // namespace SOUND::VIEWS::ROLL::SHEET
