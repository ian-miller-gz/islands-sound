// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

struct Fence {
  Integer high = 0, low = 0;
};

auto fenced(const SHEET::Sheet &sheet, const SHEET::Row &row) -> Fence {
  Fence fence = {
    sheet.staves.front().top, sheet.staves.back().top + SHEET::SPAN};
  for (Whole bar = row.first; bar < row.last; ++bar) {
    fence.high = std::min(fence.high, sheet.measures[bar].high);
    fence.low = std::max(fence.low, sheet.measures[bar].low);
  }
  return {fence.high - SHEET::AIR, fence.low + SHEET::AIR};
}

auto stepped(const SHEET::Source &page) -> Float {
  return VIEWS::ROLL::STEP * page.edge / (SHEET::RATIO::EDGE * SHEET::SPACES);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::stacked(Sheet &sheet) {
  const Float step = ::stepped(sheet.source);
  Float north = 0.0f;
  for (Row &row : sheet.rows) {
    const Fence fence = ::fenced(sheet, row);
    const Float over = std::ceil(sheet.source.zone / step) * step;
    row.north = north;
    row.top = north + over - Float(fence.high - CEILING) * STEP * row.size;
    const Float seats = Float(fence.low - fence.high + 1);
    row.deep = over + std::ceil(seats * row.size * STEP / step) * step;
    north += row.deep;
  }
}
