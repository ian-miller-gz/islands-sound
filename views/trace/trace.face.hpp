// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../timeline.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::TRACE {

constexpr STRING::Hot ROWS = "trace.rows";
constexpr STRING::Hot LANES = "trace.lanes";
constexpr STRING::Hot CLIPS = "trace.clips";

auto crumbs(Whole region) -> Vector<String>;

void enter(Whole region, Whole crumb);

auto aimed(Whole region) -> Whole;

auto scoped(Whole region) -> Flag;

void unscope(Whole region);

namespace GET {

auto list() -> STRING::Hot;

}  // namespace GET

}  // namespace SOUND::VIEWS::TRACE
