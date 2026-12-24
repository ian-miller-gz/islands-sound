// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"

namespace {
constexpr Whole HALVES = 2;

auto gap(Whole one, Whole two) -> Whole {
  return one > two ? one - two : two - one;
}
}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::lined(
  const Vector<Bar> &bars, Whole at, Whole step) -> Whole {
  const Bar &bar = bars[held(bars, at)];
  const Whole into = at - bar.at;
  const Whole line =
    std::min((into + step / ::HALVES) / step * step, bar.length);
  const Flag closed = ::gap(bar.length, into) < ::gap(line, into);
  return bar.at + (closed ? bar.length : line);
}

auto SOUND::VIEWS::ROLL::SHEET::ahead(
  const Vector<Bar> &bars, Whole at, Whole step) -> Whole {
  const Bar &bar = bars[held(bars, at)];
  const Whole next = (at - bar.at + step - 1) / step * step;
  return bar.at + std::min(next, bar.length);
}
