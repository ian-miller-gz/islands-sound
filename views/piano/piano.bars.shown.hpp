// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../transport.hpp"
#include "../views.changes.hpp"
#include "piano.bars.hpp"

namespace SOUND::VIEWS::ROLL::BARS::SHOWN {

template <auto kept>
auto stands(const Bar &bar) -> Flag {
  return CHANGES::stands(TRANSPORT::held().*kept, bar.from);
}

template <auto kept>
auto bare(const Bar &bar) -> Flag {
  return !stands<kept>(bar);
}

template <auto kept>
auto later(const Bar &bar) -> Flag {
  return bar.from > 0 && stands<kept>(bar);
}

auto looping(const Bar &bar) -> Flag;
auto unlooped(const Bar &bar) -> Flag;

auto unopened(const Bar &bar) -> Flag;
auto unclosed(const Bar &bar) -> Flag;
auto ended(const Bar &bar) -> Flag;

}  // namespace SOUND::VIEWS::ROLL::BARS::SHOWN
