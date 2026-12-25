// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::TIMELINE::READING {

void tend(Whole head);

void need(Whole stock);

void finish();

auto settled() -> Flag;

auto carried(Whole stock) -> Whole;

auto pending() -> Whole;
auto read() -> Whole;

auto named() -> String;

void close();

}  // namespace SOUND::TIMELINE::READING
