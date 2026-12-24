// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.chords.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

auto moments(const Measure &measure, const Bar &bar) -> Vector<Column>;

void inked(Measure &measure, Flag drums);

void turned(Measure &measure, const Bar &bar);

}  // namespace SOUND::VIEWS::ROLL::SHEET
