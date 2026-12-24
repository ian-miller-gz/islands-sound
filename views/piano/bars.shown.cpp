// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.bars.shown.hpp"

namespace {
using namespace SOUND;
using VIEWS::ROLL::BARS::Bar;

auto bound() -> Flag {
  const SOUND::Span &ends = TRANSPORT::held().ends;
  return ends.to > ends.from;
}

}  // namespace

auto SOUND::VIEWS::ROLL::BARS::SHOWN::looping(const Bar &bar) -> Flag {
  const Vector<SOUND::Span> &loops = TRANSPORT::held().loops;
  return std::ranges::contains(loops, bar.from, &SOUND::Span::from);
}

auto SOUND::VIEWS::ROLL::BARS::SHOWN::unlooped(const Bar &bar) -> Flag {
  return !looping(bar);
}

auto SOUND::VIEWS::ROLL::BARS::SHOWN::unopened(const Bar &bar) -> Flag {
  return !::bound() || TRANSPORT::held().ends.from != bar.from;
}

auto SOUND::VIEWS::ROLL::BARS::SHOWN::unclosed(const Bar &bar) -> Flag {
  return !::bound() || TRANSPORT::held().ends.to != bar.to;
}

auto SOUND::VIEWS::ROLL::BARS::SHOWN::ended(const Bar &bar) -> Flag {
  return !unopened(bar) || !unclosed(bar);
}
