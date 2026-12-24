// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "params.internal.hpp"

namespace SOUND::VIEWS::RACK {

constexpr STRING::Hot GROUPED = "group";

auto group(GUI::Handle page, const String &cell, const Row &row) -> Float;

void group(GUI::Handle page);

void grouped(const Row &row, Whole pick);

void offer(
  GUI::Handle page, const String &cell, const Row &row,
  const Vector<String> &run, Whole cursor);

}  // namespace SOUND::VIEWS::RACK
