// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.steps.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

struct Part {
  Whole from = 0, to = 0, voice = 0;
  Vector<const Tone *> tones;
};

auto parted(const Vector<const Tone *> &tones, const Bar &bar) -> Vector<Part>;

auto struck(const Vector<const Tone *> &tones, const Bar &bar) -> Vector<Part>;

struct Stream {
  Whole staff = 0, voice = 0;
  Flag paired = false, drums = false;
};
void written(
  Measure &measure, const Bar &bar, const Vector<Part> &parts,
  const Vector<Triplet> &triplets, const Stream &stream);

}  // namespace SOUND::VIEWS::ROLL::SHEET
