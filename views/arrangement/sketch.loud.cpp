// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sketch.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::SKETCH::Source;

auto louder(const PEAKS::Peak &peak) -> Float {
  return std::max(-peak.least, peak.most);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::SKETCH::loud(
  const Source &source, const Column &column) -> Float {
  const auto &[take, level, carried, window] = source;
  if (column.run >= carried)
    return ::louder(PEAKS::peak(take, level, 0, carried));
  if (!column.end && window < carried)
    return ::louder(PEAKS::peak(take, level, column.reads, column.run));
  const Whole head = std::min(column.run, carried - column.reads);
  return std::max(
    ::louder(PEAKS::exact(take, level, column.reads, head)),
    ::louder(PEAKS::exact(take, level, 0, column.run - head)));
}
