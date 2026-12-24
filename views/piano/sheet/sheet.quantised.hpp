// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.bars.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

auto placed(
  std::span<Tone> tones, const Bar &bar, Whole staff, Vector<Triplet> &triplets)
  -> Whole;

void ended(
  std::span<Tone> tones, const Vector<Bar> &bars,
  const Vector<Triplet> &triplets);

}  // namespace SOUND::VIEWS::ROLL::SHEET
